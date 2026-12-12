---
source_file: "src/feature/edit.cpp"
type: "code"
community: "Community 172"
location: "L1"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_172
---

# edit.cpp

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

File [src/feature/edit.cpp](vscode://file/C:/Users/3agamawy/fieldgeom/src/feature/edit.cpp) · 489 lines

Recent commits:

- 2026-12-11 · `e7fd5d6b8` · Phase 1.5: three surface paths, scan read-outs, curvature, making checks, round features and their edits

Opening comment:

```cpp
// Sign convention: NEGATIVE inside (union = min). Units: millimetres.
```

> [!abstract]- Full source (489 lines)
> ```cpp
> // Sign convention: NEGATIVE inside (union = min). Units: millimetres.
> #include "fieldgeom/feature/edit.h"
>
> #include <algorithm>
> #include <cmath>
> #include <numbers>
> #include <utility>
>
> #include "fieldgeom/eval/evaluator.h"
>
> namespace fg::feature {
> namespace {
>
> using graph::Kind;
> using graph::Node;
> using graph::NodeId;
> using graph::Scalar;
>
> constexpr double kTurn = 2.0 * std::numbers::pi;
> constexpr int kSectors = 72;
> constexpr double kOffSeam = 0.37;
> // Faces of a cylinder and of a cone, as fieldgeom/prim/primitive.h numbers them.
> constexpr std::uint32_t kSide = 0;
> constexpr std::uint32_t kBottom = 1;
> constexpr std::uint32_t kTop = 2;
>
> Vec3 unit(const Vec3& v) {
>   const double l = norm(v);
>   return l > 0.0 ? v / l : v;
> }
>
> // A frame whose z runs along `axis`, with its origin at `at`.
> Frame3 frame_along(const Vec3& at, const Vec3& axis) {
>   Frame3 f;
>   f.origin = at;
>   f.z = unit(axis);
>   const Vec3 other = std::abs(f.z.x) < 0.6 ? Vec3{1.0, 0.0, 0.0} : Vec3{0.0, 1.0, 0.0};
>   f.x = unit(cross(other, f.z));
>   f.y = cross(f.z, f.x);
>   return f;
> }
>
> // One round piece between two points of an axis: a cylinder, or a cone when the radii differ.
> struct Piece {
>   Vec3 from;
>   Vec3 to;
>   double r_from = 0.0;
>   double r_to = 0.0;
> };
>
> Node primitive(const Piece& p, std::string name) {
>   Node n;
>   n.name = std::move(name);
>   const double height = norm(p.to - p.from);
>   if (p.r_from == p.r_to) {
>     n.kind = Kind::Cylinder;
>     n.args = {Scalar{2.0 * p.r_from}, Scalar{height}};
>   } else {
>     n.kind = Kind::Cone;
>     n.args = {Scalar{2.0 * p.r_from}, Scalar{2.0 * p.r_to}, Scalar{height}};
>   }
>   return n;
> }
>
> Node placed(const Piece& p, NodeId input) {
>   const Frame3 f = frame_along(0.5 * (p.from + p.to), p.to - p.from);
>   Node n;
>   n.kind = Kind::Transform;
>   n.inputs = {input};
>   for (const Vec3& v : {f.origin, f.x, f.y, f.z}) {
>     n.args.push_back(Scalar{v.x});
>     n.args.push_back(Scalar{v.y});
>     n.args.push_back(Scalar{v.z});
>   }
>   return n;
> }
>
> // The pieces of an edit: what takes the imported feature away, and what makes it again with the
> // radius and the place asked for.
> struct Pieces {
>   std::vector<Piece> plugs;
>   std::vector<Piece> makers;
> };
>
> Pieces pieces(const EditedRound& e) {
>   const RoundFeature& f = e.imported;
>   const Vec3 axis = unit(f.to - f.from);
>   const double over = e.over;
>   Pieces out;
>   if (!f.material) {
>     // The plug: wider than the hole, flush with an open end, and a little below a floor. Where
>     // a countersink follows, it reaches a little into the countersink's own plug.
>     const auto past = [&](RoundEnd end) { return end == RoundEnd::Open ? 0.0 : over; };
>     out.plugs.push_back({f.from - past(f.end_from) * axis, f.to + past(f.end_to) * axis,
>                          f.radius + over, f.radius + over});
>     // The cutter: the new radius at the new place. It passes beyond an open end, ends exactly
>     // at a floor, and reaches a little into a countersink's own cutter.
>     const auto beyond = [&](RoundEnd end) { return end == RoundEnd::Flat ? 0.0 : over; };
>     out.makers.push_back({f.from + e.shift - beyond(f.end_from) * axis,
>                           f.to + e.shift + beyond(f.end_to) * axis, e.radius, e.radius});
>     for (const RoundFeature& c : e.with) {
>       // A countersink runs from the hole's rim (narrow) to the face it opens on (wide). It keeps
>       // its depth and its angle: its wide end grows and shrinks with the hole.
>       const Vec3 way = unit(c.to - c.from);
>       const double height = norm(c.to - c.from);
>       const double slope = (c.radius_to - c.radius) / height;
>       out.plugs.push_back({c.from, c.to, c.radius + over, c.radius_to + over});
>       const double grown = e.radius - f.radius;
>       out.makers.push_back({c.from + e.shift, c.to + e.shift + over * way, c.radius + grown,
>                             c.radius_to + grown + slope * over});
>     }
>   } else {
>     // A boss is cut off down to the face it stands on, with a cutter wider than it that passes
>     // beyond its top. The new one reaches a little into the part below and ends at the old top.
>     out.plugs.push_back({f.from, f.to + over * axis, f.radius + over, f.radius + over});
>     out.makers.push_back({f.from + e.shift - over * axis, f.to + e.shift, e.radius, e.radius});
>   }
>   return out;
> }
>
> std::string what_of(const RoundFeature& f) { return std::string(f.material ? "boss" : "hole"); }
>
> EditPlan refuse(std::string why) {
>   EditPlan p;
>   p.why = std::move(why);
>   return p;
> }
>
> // ------------------------------------------------------------------------------- the state
> struct Local {
>   std::shared_ptr<const compile::Program> program;
>   double on = 0.0;  // a point this near to the surface counts as on it, bound not counted
> };
>
> Local local(const graph::Shape& shape, NodeId root, const compile::Resources& resources) {
>   Local out;
>   out.program = compile::compile(shape.graph, root, resources).program;
>   if (out.program != nullptr) {
>     const Box3& b = out.program->bounds;
>     const double size = norm(b.hi - b.lo);
>     out.on = 1e-9 * (1.0 + (std::isfinite(size) ? size : 1.0));
>   }
>   return out;
> }
>
> // Places on a round wall between two points of its axis, away from its ends.
> std::vector<Vec3> ring_places(const Vec3& from, const Vec3& to, double radius) {
>   std::vector<Vec3> out;
>   const Frame3 f = frame_along(from, to - from);
>   const double height = norm(to - from);
>   for (const double share : {0.25, 0.5, 0.75}) {
>     for (int i = 0; i < kSectors; ++i) {
>       const double angle = (i + kOffSeam) * kTurn / kSectors;
>       out.push_back(from + share * height * f.z +
>                     radius * (std::cos(angle) * f.x + std::sin(angle) * f.y));
>     }
>   }
>   return out;
> }
>
> void touch(std::vector<PatchId>& touched, const PatchId& p) {
>   if (p.none()) return;
>   for (const PatchId& t : touched) {
>     if (t.bits == p.bits) return;
>   }
>   touched.push_back(p);
> }
>
> }  // namespace
>
> std::string_view edit_op_name(EditOp op) {
>   switch (op) {
>     case EditOp::Resize:
>       return "resize";
>     case EditOp::Move:
>       return "move";
>     case EditOp::Remove:
>       return "remove";
>   }
>   return "remove";
> }
>
> std::string_view edit_state_name(EditState s) {
>   switch (s) {
>     case EditState::Ok:
>       return "ok";
>     case EditState::Changed:
>       return "changed";
>     case EditState::Ambiguous:
>       return "ambiguous";
>     case EditState::Broken:
>       return "broken";
>   }
>   return "broken";
> }
>
> std::size_t find_edit(const EditBook& book, NodeId solid, const RoundFeature& feature) {
>   for (std::size_t i = 0; i < book.edits.size(); ++i) {
>     if (book.edits[i].solid == solid && book.edits[i].imported.faces == feature.faces) return i;
>   }
>   return book.edits.size();
> }
>
> EditPlan plan_edit(const graph::Shape& shape, const EditBook& book, NodeId solid,
>                    const RoundFeatures& recognised, std::uint32_t index, const RoundEdit& edit,
>                    double size, double tolerance) {
>   if (index >= recognised.list.size()) return refuse("the part has no such feature");
>   const RoundFeature& f = recognised.list[index];
>   if (f.state != Recognition::Recognized) {
>     return refuse("the feature is " + std::string(recognition_name(f.state)) + ": " + f.reason);
>   }
>   if (f.kind == RoundKind::Countersink) {
>     return refuse("a countersink is edited with its hole: edit the hole it belongs to");
>   }
>   if (f.kind != RoundKind::Hole && f.kind != RoundKind::Boss) {
>     return refuse("edits of a " + std::string(round_kind_name(f.kind)) + " are not built");
>   }
>   if (shape.graph.find(solid) == nullptr) return refuse("the shape has no such solid");
>   const Vec3 axis = unit(f.to - f.from);
>   if (!(norm(f.to - f.from) > 0.0) || !(f.radius > 0.0)) {
>     return refuse("the feature has no length or no radius");
>   }
>
>   EditPlan plan;
>   plan.book = book;
>   const std::size_t known = find_edit(book, solid, f);
>   EditedRound e;
>   if (known < book.edits.size()) {
>     e = book.edits[known];
>   } else {
>     e.solid = solid;
>     e.imported = f;
>     e.radius = f.radius;
>     e.over = std::max({64.0 * tolerance, 1e-5 * (std::isfinite(size) ? size : 1.0), 1e-6});
>     if (!f.material) {
>       for (const RoundFeature& c : recognised.list) {
>         if (c.kind == RoundKind::Countersink && c.of == index &&
>             c.state == Recognition::Recognized) {
>           e.with.push_back(c);
>         }
>       }
>     }
>   }
>   switch (edit.op) {
>     case EditOp::Resize:
>       if (!std::isfinite(edit.radius) || !(edit.radius > 0.0)) {
>         return refuse("a radius above 0 is needed");
>       }
>       e.radius = edit.radius;
>       e.removed = false;
>       break;
>     case EditOp::Move:
>       if (!is_finite(edit.by) || !(norm(edit.by) > 0.0)) {
>         return refuse("a move needs a distance");
>       }
>       if (std::abs(dot(edit.by, axis)) > 1e-9 * (1.0 + norm(edit.by))) {
>         return refuse(
>             "a move along the feature's own axis is a change of its depth or height, "
>             "which is not built: move it square to its axis");
>       }
>       e.shift = e.shift + edit.by;
>       e.removed = false;
>       break;
>     case EditOp::Remove:
>       e.removed = true;
>       break;
>   }
>   for (const RoundFeature& c : e.with) {
>     if (!(c.radius + (e.radius - f.radius) > 0.0)) {
>       return refuse("the countersink that goes with the hole would have no radius left");
>     }
>   }
>   plan.label = std::string(edit_op_name(edit.op)) + " " + what_of(f);
>   const Pieces made = pieces(e);
>
>   if (known < book.edits.size()) {
>     // Edited before: its nodes are there. Only what makes it again changes.
>     for (std::size_t i = 0; i < made.makers.size(); ++i) {
>       Node leaf = primitive(made.makers[i], {});
>       const Node* old_leaf = shape.graph.find(e.maker_leaves[i]);
>       const Node* old_place = shape.graph.find(e.makers[i]);
>       if (old_leaf == nullptr || old_place == nullptr) {
>         return refuse("the nodes of the earlier edit are no longer in the shape");
>       }
>       leaf.id = old_leaf->id;
>       leaf.name = old_leaf->name;
>       Node place = placed(made.makers[i], leaf.id);
>       place.id = old_place->id;
>       place.name = old_place->name;
>       plan.commands.push_back(graph::SetNode{leaf});
>       plan.commands.push_back(graph::SetNode{place});
>       plan.commands.push_back(graph::SetSuppressed{place.id, e.removed});
>     }
>     plan.book.edits[known] = e;
>     plan.ok = true;
>     return plan;
>   }
>
>   // The first edit of this feature: its plug, what makes it again, and two nodes that wrap what
>   // stood for the solid until now.
>   const auto top = book.top.find(solid.v);
>   e.below = top == book.top.end() ? solid : top->second;
>   std::uint64_t next = shape.graph.next_node_id();
>   const std::string tag = what_of(f) + " at face " + std::to_string(f.faces.front());
>   const auto add = [&](Node n) {
>     n.id = NodeId{next++};
>     plan.commands.push_back(graph::AddNode{n});
>     return n.id;
>   };
>   for (const Piece& p : made.plugs) {
>     const NodeId leaf = add(primitive(p, (f.material ? "cut off " : "plug of ") + tag));
>     e.plug_leaves.push_back(leaf);
>     e.plugs.push_back(add(placed(p, leaf)));
>   }
>   for (const Piece& p : made.makers) {
>     const NodeId leaf = add(primitive(p, "new " + tag));
>     e.maker_leaves.push_back(leaf);
>     Node place = placed(p, leaf);
>     place.suppressed = e.removed;
>     e.makers.push_back(add(place));
>   }
>   // A hole: (below with its plugs) minus the cutters. A boss: (below minus what cuts it off)
>   // with the new one joined on.
>   Node first;
>   Node last;
>   first.kind = f.material ? Kind::Difference : Kind::Union;
>   first.inputs = {e.below};
>   first.inputs.insert(first.inputs.end(), e.plugs.begin(), e.plugs.end());
>   first.name = "without the imported " + tag;
>   e.first = add(first);
>   last.kind = f.material ? Kind::Union : Kind::Difference;
>   last.inputs = {e.first};
>   last.inputs.insert(last.inputs.end(), e.makers.begin(), e.makers.end());
>   last.name = "with the edited " + tag;
>   e.last = add(last);
>   // Whatever used the solid now uses the wrapped one.
>   for (const Node& n : shape.graph.nodes()) {
>     if (std::find(n.inputs.begin(), n.inputs.end(), e.below) == n.inputs.end()) continue;
>     Node changed = n;
>     std::replace(changed.inputs.begin(), changed.inputs.end(), e.below, e.last);
>     plan.commands.push_back(graph::SetNode{changed});
>   }
>   if (shape.root == e.below) plan.commands.push_back(graph::SetRoot{e.last});
>   // The record of the edit: it owns the new nodes and names the new faces.
>   graph::Feature record;
>   record.kind = f.material ? "boss" : "hole";
>   record.name = "edit of the " + tag;
>   record.note =
>       "An edit of a feature recognised on an imported part. The imported solid is "
>       "not changed: a plug takes the feature away and these nodes make it again.";
>   record.makers = e.plugs;
>   record.makers.insert(record.makers.end(), e.makers.begin(), e.makers.end());
>   if (!f.material) {
>     // The cutter's z runs from the hole's `from` end to its `to` end.
>     record.faces.push_back({"wall", 1, {e.maker_leaves[0], kSide}});
>     if (f.end_from == RoundEnd::Flat) {
>       record.faces.push_back({"floor", 1, {e.maker_leaves[0], kBottom}});
>     } else if (e.with.empty()) {
>       record.faces.push_back({"exit", 1, {e.maker_leaves[0], kBottom}});
>     }
>     if (e.with.empty()) record.faces.push_back({"entry", 1, {e.maker_leaves[0], kTop}});
>   } else {
>     record.faces.push_back({"side", 1, {e.maker_leaves[0], kSide}});
>     record.faces.push_back({"top", 1, {e.maker_leaves[0], kTop}});
>   }
>   e.feature = graph::FeatureId{shape.features.next_feature};
>   plan.commands.push_back(graph::DeclareFeature{record});
>   plan.book.edits.push_back(e);
>   plan.book.top[solid.v] = e.last;
>   plan.ok = true;
>   return plan;
> }
>
> RoundStatus status(const graph::Shape& shape, const EditBook& book, std::size_t edit,
>                    const compile::Resources& resources) {
>   RoundStatus out;
>   if (edit >= book.edits.size()) return out;  // never edited: as imported
>   const EditedRound& e = book.edits[edit];
>   const RoundFeature& f = e.imported;
>   const auto top = book.top.find(e.solid.v);
>   const Local whole = local(shape, top == book.top.end() ? e.last : top->second, resources);
>   const Local before = local(shape, e.below, resources);   // the solid before this feature's edit
>   const Local between = local(shape, e.first, resources);  // without the imported feature
>   if (whole.program == nullptr || before.program == nullptr || between.program == nullptr) {
>     out.state = EditState::Broken;
>     out.reason = "the edited part has no field";
>     return out;
>   }
>   const auto ask = [&](const Local& where, const Vec3& p) {
>     ++out.asked;
>     const eval::Sample s = eval::evaluate(*where.program, p).sample;
>     out.bound_only += s.status == eval::Status::BoundOnly ? 1 : 0;
>     return s;
>   };
>   const auto on = [](const Local& where, const eval::Sample& s) {
>     return s.status != eval::Status::Unknown && std::abs(s.value) <= where.on + s.error_bound;
>   };
>   const std::string what = what_of(f);
>
>   // 1. What takes the imported feature away must stay inside what it replaces. The plug of a
>   // hole lies in the material round the hole: a place of it that was in the open before reaches
>   // another opening. What cuts a boss off lies in the open round the boss: a place of it that
>   // was in the material reaches something that stands next to the boss.
>   for (const Vec3& p : ring_places(f.from, f.to, f.radius + e.over)) {
>     const eval::Sample s = ask(before, p);
>     const bool in_material = s.status != eval::Status::Unknown && s.value < -s.error_bound;
>     const bool in_open = s.status != eval::Status::Unknown && s.value > s.error_bound;
>     if (f.material ? !in_open : !in_material) touch(out.touched, s.patch);
>   }
>   const bool neighbour = !out.touched.empty();
>
>   // 2. The imported wall must show no more, unless the edit left the feature where it was with
>   // the size it had.
>   std::uint32_t old_shown = 0;
>   for (const Vec3& p : ring_places(f.from, f.to, f.radius)) {
>     const eval::Sample s = ask(whole, p);
>     if (on(whole, s) && s.patch.node() == e.solid.v) ++old_shown;
>   }
>
>   // 3. The new wall: every place of it is on the part and carries the edit's own record.
>   if (!e.removed) {
>     const NodeId wall = e.maker_leaves[0];
>     for (const Vec3& p : ring_places(f.from + e.shift, f.to + e.shift, e.radius)) {
>       ++out.places;
>       const eval::Sample s = ask(whole, p);
>       if (on(whole, s) && s.patch.node() == wall.v && s.patch.face() == kSide) {
>         ++out.shown;
>         continue;
>       }
>       // Not there. Either the place was in the open before the cut (a hole) or is buried now
>       // (a boss): the face nearest to it says what the edit ran into.
>       const eval::Sample was = ask(between, p);
>       touch(out.touched, f.material ? s.patch : was.patch.none() ? s.patch : was.patch);
>     }
>   }
>   std::sort(out.touched.begin(), out.touched.end(),
>             [](const PatchId& a, const PatchId& b) { return a.bits < b.bits; });
>
>   const std::string reaches = "it reaches " + std::to_string(out.touched.size()) +
>                               (out.touched.size() == 1 ? " other face" : " other faces");
>   if (old_shown != 0) {
>     out.state = EditState::Broken;
>     out.reason = "the wall of the imported " + what + " still shows at " +
>                  std::to_string(old_shown) + " of " + std::to_string(3 * kSectors) + " places";
>     return out;
>   }
>   if (e.removed) {
>     out.state = neighbour ? EditState::Ambiguous : EditState::Changed;
>     out.reason =
>         neighbour ? "removed, and " +
>                         (f.material ? std::string("what cuts it off") : std::string("its plug")) +
>                         " meets something next to it: " + reaches
>                   : "removed";
>     return out;
>   }
>   if (out.shown == 0) {
>     out.state = EditState::Broken;
>     out.reason = "the new " + what + " shows nowhere on the part";
>     return out;
>   }
>   if (out.shown != out.places || neighbour) {
>     out.state = EditState::Ambiguous;
>     out.reason = out.shown != out.places
>                      ? "its new wall is there at " + std::to_string(out.shown) + " of " +
>                            std::to_string(out.places) +
>                            " places: it runs into a neighbour or out of the part, and " + reaches
>                      : "the imported " + what + " had something next to it: " + reaches;
>     return out;
>   }
>   out.state = EditState::Changed;
>   out.reason = "edited: radius " + std::to_string(e.radius) + " mm" +
>                (norm(e.shift) > 0.0 ? ", moved by " + std::to_string(norm(e.shift)) + " mm" : "");
>   return out;
> }
>
> void write_json(const RoundStatus& s, JsonWriter& w) {
>   w.begin_object();
>   w.key("state").text(edit_state_name(s.state));
>   w.key("reason").text(s.reason);
>   w.key("places").count(s.places);
>   w.key("shown").count(s.shown);
>   w.key("bound_only").count(s.bound_only);
>   w.key("touched").begin_array(true);
>   for (const PatchId& p : s.touched) w.text(to_text(p));
>   w.end_array();
>   w.end_object();
> }
>
> }  // namespace fg::feature
> ```
<!-- context:end -->

## Connections
- [[Local]] - `contains` [EXTRACTED]
- [[Numbers_3]] - `imports` [EXTRACTED]
- [[Piece_5]] - `contains` [EXTRACTED]
- [[Pieces_1]] - `contains` [EXTRACTED]
- [[algorithm]] - `imports` [EXTRACTED]
- [[cmath]] - `imports` [EXTRACTED]
- [[edit.h]] - `imports` [EXTRACTED]
- [[edit_op_name()]] - `contains` [EXTRACTED]
- [[edit_state_name()]] - `contains` [EXTRACTED]
- [[evaluator.h]] - `imports` [EXTRACTED]
- [[find_edit()]] - `contains` [EXTRACTED]
- [[frame_along()]] - `contains` [EXTRACTED]
- [[local()]] - `contains` [EXTRACTED]
- [[pieces()]] - `contains` [EXTRACTED]
- [[placed()_1]] - `contains` [EXTRACTED]
- [[plan_edit()]] - `contains` [EXTRACTED]
- [[primitive()]] - `contains` [EXTRACTED]
- [[refuse()]] - `contains` [EXTRACTED]
- [[ring_places()]] - `contains` [EXTRACTED]
- [[status()]] - `contains` [EXTRACTED]
- [[touch()_1]] - `contains` [EXTRACTED]
- [[unit()_1]] - `contains` [EXTRACTED]
- [[utility]] - `imports` [EXTRACTED]
- [[what_of()]] - `contains` [EXTRACTED]
- [[write_json()]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_172
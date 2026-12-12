---
source_file: "src/feature/check.cpp"
type: "code"
community: "Community 334"
location: "L1"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_334
---

# feature/check.cpp

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

File [src/feature/check.cpp](vscode://file/C:/Users/3agamawy/fieldgeom/src/feature/check.cpp) · 483 lines

Recent commits:

- 2026-12-11 · `1777200ea` · Phase 1 up to Gate 1: steps 1 to 7, shapes in Python, viewer sizes, five planned steps
- 2026-12-05 · `b303582da` · feature layer: features over the graph, edits as commands, a state for every feature

Opening comment:

```cpp
// Sign convention: NEGATIVE inside (union = min). Units: millimetres.
```

> [!abstract]- Full source (483 lines)
> ```cpp
> // Sign convention: NEGATIVE inside (union = min). Units: millimetres.
> #include "fieldgeom/feature/check.h"
>
> #include <algorithm>
> #include <cmath>
> #include <map>
> #include <numbers>
> #include <random>
> #include <set>
> #include <utility>
>
> #include "fieldgeom/brep/face_set.h"
> #include "fieldgeom/eval/evaluator.h"
> #include "fieldgeom/prim/primitive.h"
>
> namespace fg::feature {
> namespace {
>
> using graph::Expect;
> using graph::FaceName;
> using graph::FaceOrigin;
> using graph::Feature;
> using graph::Graph;
> using graph::NodeId;
>
> bool is_primitive(compile::LeafKind k) { return static_cast<int>(k) < prim::kShapeCount; }
> prim::Shape shape_of(compile::LeafKind k) { return static_cast<prim::Shape>(k); }
> // A primitive that is round about its own z axis: its faces can be cut into sectors.
> bool has_axis(compile::LeafKind k) {
>   return k == compile::LeafKind::Sphere || k == compile::LeafKind::Cylinder ||
>          k == compile::LeafKind::Capsule || k == compile::LeafKind::Cone ||
>          k == compile::LeafKind::Torus;
> }
>
> std::uint32_t face_count(const compile::Program& program, const compile::Leaf& leaf) {
>   if (is_primitive(leaf.kind)) {
>     return static_cast<std::uint32_t>(prim::face_count(shape_of(leaf.kind)));
>   }
>   if (leaf.kind == compile::LeafKind::FaceSet && leaf.resource < program.face_sets.size() &&
>       program.face_sets[leaf.resource] != nullptr) {
>     return program.face_sets[leaf.resource]->info().faces;
>   }
>   return 0;
> }
>
> // A cap of a cone that has shrunk to a tip keeps its number and is never reported: it is no
> // surface. The sizes of a cone are (radius at z-, radius at z+, height).
> bool face_exists(const compile::Leaf& leaf, std::uint32_t face) {
>   if (leaf.kind != compile::LeafKind::Cone || face == 0) {
>     return true;
>   }
>   return leaf.params[face - 1] > 0.0;
> }
>
> bool finite(const Box3& b) {
>   return std::isfinite(b.lo.x) && std::isfinite(b.lo.y) && std::isfinite(b.lo.z) &&
>          std::isfinite(b.hi.x) && std::isfinite(b.hi.y) && std::isfinite(b.hi.z);
> }
>
> // What the samples on one face of one leaf found.
> struct Tally {
>   std::uint32_t samples = 0;
>   std::uint32_t shown = 0;
>   std::uint32_t covered = 0;
>   std::uint32_t unknown = 0;
>   std::uint32_t bound_only = 0;
>   std::vector<std::uint8_t> has;    // per sector: a sample fell there
>   std::vector<std::uint8_t> shows;  // per sector: one of them shows
> };
> struct LeafTally {
>   bool sampled = false;  // false: the leaf has no box to take points from
>   std::vector<Tally> faces;
> };
>
> // Seeded points in the leaf's box, each moved onto the leaf's surface, and the whole shape asked
> // at each of them.
> LeafTally sample_leaf(const compile::Program& program, std::uint32_t index,
>                       const CheckOptions& options) {
>   const compile::Leaf& leaf = program.leaves[index];
>   LeafTally out;
>   const std::uint32_t count = face_count(program, leaf);
>   out.faces.resize(count);
>   for (Tally& t : out.faces) {
>     t.has.assign(options.sectors, 0);
>     t.shows.assign(options.sectors, 0);
>   }
>   Box3 box = leaf.bounds;
>   if (!finite(box)) {  // a plane has no end: the part of it that lies in the box of the shape
>     box = program.bounds;
>   }
>   if (!finite(box) || count == 0 || options.sectors == 0) {
>     return out;
>   }
>   const Vec3 size = box.hi - box.lo;
>   std::mt19937_64 rng(options.seed ^ (leaf.source.v * 0x9e3779b97f4a7c15ULL) ^
>                       (std::uint64_t{leaf.instance} << 32));
>   // Not std::uniform_real_distribution: its numbers differ between standard libraries.
>   const auto unit = [&rng] { return static_cast<double>(rng() >> 11) * 0x1.0p-53; };
>   const bool round = has_axis(leaf.kind);
>   const std::uint32_t n = is_primitive(leaf.kind) ? options.samples : options.imported_samples;
>   for (std::uint32_t i = 0; i < n; ++i) {
>     const double ux = unit();
>     const double uy = unit();
>     const double uz = unit();
>     const Vec3 p{box.lo.x + ux * size.x, box.lo.y + uy * size.y, box.lo.z + uz * size.z};
>     const compile::LeafSample on_leaf = compile::leaf_eval(program, index, p);
>     if (!on_leaf.has_closest || on_leaf.face >= count) {
>       continue;
>     }
>     const Vec3 q = on_leaf.closest.mid();
>     if (!std::isfinite(q.x) || !std::isfinite(q.y) || !std::isfinite(q.z)) {
>       continue;
>     }
>     std::uint32_t sector = 0;
>     if (round) {
>       const Vec3 own = leaf.place.to_local.apply(IVec3(q)).mid();
>       const double turn = (std::atan2(own.y, own.x) + std::numbers::pi) / (2.0 * std::numbers::pi);
>       sector = std::min(options.sectors - 1,
>                         static_cast<std::uint32_t>(turn * static_cast<double>(options.sectors)));
>     }
>     Tally& t = out.faces[on_leaf.face];
>     ++t.samples;
>     t.has[sector] = 1;
>     const eval::Detail at = eval::evaluate(program, q);
>     if (at.sample.status == eval::Status::Unknown) {
>       ++t.unknown;
>       continue;
>     }
>     // On the surface of the part: the min/max expression is zero there.
>     if (at.field.lo() > kOnSurface || at.field.hi() < -kOnSurface) {
>       continue;
>     }
>     t.bound_only += at.sample.status == eval::Status::BoundOnly ? 1 : 0;
>     if (at.sample.patch == compile::patch_of(leaf, on_leaf.face)) {
>       ++t.shown;
>       t.shows[sector] = 1;
>     } else {
>       ++t.covered;
>     }
>   }
>   out.sampled = true;
>   return out;
> }
>
> // The node and every node under it.
> std::set<std::uint64_t> nodes_under(const Graph& graph, NodeId top) {
>   std::set<std::uint64_t> seen;
>   std::vector<NodeId> open{top};
>   while (!open.empty()) {
>     const NodeId at = open.back();
>     open.pop_back();
>     const graph::Node* n = graph.find(at);
>     if (n == nullptr || !seen.insert(at.v).second) {
>       continue;
>     }
>     open.insert(open.end(), n->inputs.begin(), n->inputs.end());
>   }
>   return seen;
> }
>
> std::string node_text(const Graph& graph, NodeId id) {
>   const graph::Node* n = graph.find(id);
>   if (n == nullptr) {
>     return "node #" + std::to_string(id.v);
>   }
>   return std::string(graph::kind_name(n->kind)) + " #" + std::to_string(id.v) +
>          (n->name.empty() ? "" : " \"" + n->name + "\"");
> }
>
> std::string face_text(const FaceName& n) {
>   return "\"" + n.role + "\"" + (n.number == 1 ? "" : " " + std::to_string(n.number));
> }
>
> int rank(State s) {
>   switch (s) {
>     case State::Ok:
>       return 0;
>     case State::NotChecked:
>       return 1;
>     case State::Changed:
>       return 2;
>     case State::Broken:
>       return 3;
>     case State::Waiting:
>       return 4;
>     case State::Missing:
>       return 5;
>   }
>   return 0;
> }
>
> // Keeps the worst finding, and of two equally bad ones the first.
> void note(Status& s, State state, std::string what, std::string where, std::string remedy) {
>   if (rank(state) <= rank(s.state)) {
>     return;
>   }
>   s.state = state;
>   s.what = std::move(what);
>   s.where = std::move(where);
>   s.remedy = std::move(remedy);
> }
>
> class Checker {
>  public:
>   Checker(const graph::Shape& shape, const compile::Program* program, const CheckOptions& options)
>       : shape_(shape), program_(program), options_(options) {
>     if (program_ != nullptr) {
>       for (std::uint32_t i = 0; i < program_->leaves.size(); ++i) {
>         leaves_[program_->leaves[i].source.v].push_back(i);
>       }
>     }
>   }
>
>   Status of(const Feature& f) {
>     const Graph& g = shape_.graph;
>     Status s;
>     s.feature = f.id;
>     s.state = State::Ok;
>     for (const FaceName& name : f.faces) {
>       FaceCheck c;
>       c.name = name;
>       c.expect = graph::expect_of(f.kind, name.role);
>       s.faces.push_back(std::move(c));
>     }
>
>     // What the graph alone shows: a maker that is gone, or that is switched off.
>     for (const NodeId maker : f.makers) {
>       if (g.find(maker) == nullptr) {
>         note(s, State::Missing, "its maker was deleted", "node #" + std::to_string(maker.v),
>              "Declare the feature on the nodes that replace it, or remove the feature.");
>       }
>     }
>     for (const FaceName& name : f.faces) {
>       if (g.find(name.origin.node) == nullptr) {
>         note(s, State::Missing, "the node of its face " + face_text(name) + " was deleted",
>              "node #" + std::to_string(name.origin.node.v),
>              "Name the face that replaces it, or remove the name.");
>       }
>     }
>     if (f.suppressed) {
>       note(s, State::Waiting, "the feature is suppressed", "the feature itself", "Unsuppress it.");
>     }
>     for (const NodeId maker : f.makers) {
>       const graph::Node* n = g.find(maker);
>       if (n != nullptr && n->suppressed) {
>         note(s, State::Waiting, "its maker is suppressed", node_text(g, maker),
>              "Unsuppress the node.");
>       }
>     }
>     if (rank(s.state) >= rank(State::Waiting)) {
>       return s;
>     }
>
>     if (program_ == nullptr) {
>       note(s, State::NotChecked, "the shape has no field, so its faces cannot be looked at",
>            "the shape", "Repair what stops the shape from being built.");
>       return s;
>     }
>     for (const NodeId maker : f.makers) {
>       bool part_of_it = false;
>       for (const std::uint64_t under : nodes_under(g, maker)) {
>         part_of_it = part_of_it || leaves_.contains(under);
>       }
>       if (!part_of_it) {
>         note(s, State::Broken, "its maker is not part of the shape", node_text(g, maker),
>              "Build the shape from this node again, or declare the feature on other nodes.");
>       }
>     }
>     for (FaceCheck& c : s.faces) {
>       face(c, s);
>     }
>
>     // What its kind asks for beyond the faces it names.
>     if (const graph::KindRule* rule = graph::kind_rule(f.kind)) {
>       for (const graph::RoleRule& r : rule->roles) {
>         const bool named = std::any_of(f.faces.begin(), f.faces.end(),
>                                        [&](const FaceName& n) { return n.role == r.role; });
>         if (r.required && !named) {
>           note(s, State::NotChecked,
>                "it names no \"" + std::string(r.role) + "\" (" + std::string(r.meaning) +
>                    "), so that part of it cannot be checked",
>                "the feature itself", "Name the face.");
>         }
>       }
>       if (rule->needs_source) {
>         const bool has_source = std::any_of(
>             f.relations.begin(), f.relations.end(),
>             [](const graph::Relation& r) { return r.kind == graph::RelationKind::PatternOf; });
>         if (!has_source) {
>           note(s, State::NotChecked, "it does not say which feature it is a copy of",
>                "the feature itself", "Add a pattern_of relation to the feature it repeats.");
>         }
>       }
>     }
>     return s;
>   }
>
>  private:
>   void face(FaceCheck& c, Status& s) {
>     const Graph& g = shape_.graph;
>     const std::string where =
>         "face " + std::to_string(c.name.origin.face) + " of " + node_text(g, c.name.origin.node);
>     const auto found = leaves_.find(c.name.origin.node.v);
>     if (found == leaves_.end()) {
>       note(s, State::Broken,
>            "its face " + face_text(c.name) + " is on a node that is not a surface of the shape",
>            where, "Name a face of a primitive or of an imported solid the shape is built from.");
>       return;
>     }
>     const std::uint32_t wanted =
>         options_.sectors * static_cast<std::uint32_t>(found->second.size());
>     bool round = true;
>     bool sampled = true;
>     for (const std::uint32_t index : found->second) {
>       const compile::Leaf& leaf = program_->leaves[index];
>       const std::uint32_t count = face_count(*program_, leaf);
>       if (c.name.origin.face >= count || !face_exists(leaf, c.name.origin.face)) {
>         note(s, State::Broken,
>              "its face " + face_text(c.name) + " names a face the node does not have (it has " +
>                  std::to_string(count) + ")",
>              where, "Name one of the node's faces.");
>         return;
>       }
>       const LeafTally& tally = sampled_leaf(index);
>       const Tally& t = tally.faces[c.name.origin.face];
>       sampled = sampled && tally.sampled;
>       round = round && has_axis(leaf.kind);
>       c.samples += t.samples;
>       c.shown += t.shown;
>       c.covered += t.covered;
>       c.unknown += t.unknown;
>       c.bound_only += t.bound_only;
>       for (std::uint32_t k = 0; k < t.has.size(); ++k) {
>         c.sectors += t.has[k];
>         c.sectors_shown += t.shows[k];
>       }
>     }
>     c.resolved = true;
>     c.checked = sampled && c.samples != 0 && c.unknown == 0;
>     const std::string name = face_text(c.name);
>     if (!c.checked) {
>       note(s, State::NotChecked,
>            c.unknown != 0 ? "the field gives no answer at " + std::to_string(c.unknown) + " of " +
>                                 std::to_string(c.samples) + " points of its face " + name
>                           : "no point could be put on its face " + name,
>            where,
>            "Nothing to do in the model: this face cannot be looked at with the field as it is.");
>       return;
>     }
>     switch (c.expect) {
>       case Expect::Some:
>         if (c.shown == 0 && c.covered != 0) {
>           note(s, State::NotChecked,
>                "its face " + name +
>                    " lies exactly where another face lies, and that one has the "
>                    "name there",
>                where, "Let the feature reach into the part instead of touching it.");
>         } else if (c.shown == 0) {
>           note(s, State::Broken, "its face " + name + " shows nowhere on the part", where,
>                "Move or resize the feature so that it meets the part, or remove it.");
>         }
>         break;
>       case Expect::Ring:
>         if (!round) {
>           c.checked = false;
>           note(s, State::NotChecked,
>                "whether its face " + name +
>                    " goes all the way round can only be looked at on a "
>                    "round face of a primitive",
>                where, "Nothing to do in the model.");
>         } else if (c.sectors_shown == 0) {
>           note(s, State::Broken, "its face " + name + " shows nowhere on the part", where,
>                "Move or resize the feature so that it meets the part, or remove it.");
>         } else if (c.sectors_shown != wanted) {
>           note(s, State::Changed,
>                "its face " + name + " no longer goes all the way round: it is open on " +
>                    std::to_string(wanted - c.sectors_shown) + " of " + std::to_string(wanted) +
>                    " sides, so it breaks out of the part",
>                where,
>                "Make it smaller or move it into the part, or declare it as what it has become.");
>         }
>         break;
>       case Expect::None:
>         if (c.shown + c.covered != 0) {
>           note(s, State::Changed,
>                "its " + name +
>                    " is an opening, and it is closed: " + std::to_string(c.shown + c.covered) +
>                    " of " + std::to_string(c.samples) + " points of it lie on the part",
>                where,
>                "Let the feature pass beyond the part there, or declare the face as what it is "
>                "now (a floor).");
>         }
>         break;
>     }
>   }
>
>   const LeafTally& sampled_leaf(std::uint32_t index) {
>     const auto found = tallies_.find(index);
>     if (found != tallies_.end()) {
>       return found->second;
>     }
>     return tallies_.emplace(index, sample_leaf(*program_, index, options_)).first->second;
>   }
>
>   const graph::Shape& shape_;
>   const compile::Program* program_;
>   CheckOptions options_;
>   std::map<std::uint64_t, std::vector<std::uint32_t>> leaves_;  // node -> its leaves
>   std::map<std::uint32_t, LeafTally> tallies_;
> };
>
> }  // namespace
>
> std::string_view state_name(State s) {
>   switch (s) {
>     case State::Ok:
>       return "ok";
>     case State::Changed:
>       return "changed";
>     case State::Broken:
>       return "broken";
>     case State::NotChecked:
>       return "not checked";
>     case State::Waiting:
>       return "waiting";
>     case State::Missing:
>       return "missing";
>   }
>   return "?";
> }
>
> std::vector<Status> check(const graph::Shape& shape, const compile::Program* program,
>                           const CheckOptions& options) {
>   Checker checker(shape, program, options);
>   std::vector<Status> out;
>   for (const Feature& f : shape.features.list) {
>     out.push_back(checker.of(f));
>   }
>   return out;
> }
>
> Coverage coverage(const graph::Shape& shape, const compile::Program& program) {
>   // Who names a face, and who owns a node: the first feature in each case.
>   std::map<FaceOrigin, graph::Owner> named;
>   std::map<std::uint64_t, graph::FeatureId> owned;
>   for (const Feature& f : shape.features.list) {
>     for (const FaceName& n : f.faces) {
>       named.emplace(n.origin, graph::Owner{f.id, n.role, n.number});
>     }
>   }
>   for (const Feature& f : shape.features.list) {
>     for (const NodeId maker : f.makers) {
>       for (const std::uint64_t under : nodes_under(shape.graph, maker)) {
>         owned.emplace(under, f.id);
>       }
>     }
>   }
>   // Every leaf once, whatever the number of its placements, in the order of the node ids.
>   std::map<std::uint64_t, const compile::Leaf*> sources;
>   for (const compile::Leaf& leaf : program.leaves) {
>     sources.emplace(leaf.source.v, &leaf);
>   }
>   Coverage out;
>   for (const auto& [node, leaf] : sources) {
>     const std::uint32_t count = face_count(program, *leaf);
>     for (std::uint32_t face = 0; face < count; ++face) {
>       if (!face_exists(*leaf, face)) {
>         continue;
>       }
>       const FaceOrigin origin{NodeId{node}, face};
>       if (const auto by_name = named.find(origin); by_name != named.end()) {
>         out.in_features.push_back({origin, by_name->second});
>       } else if (const auto by_node = owned.find(node); by_node != owned.end()) {
>         out.in_features.push_back({origin, graph::Owner{by_node->second, {}, 0}});
>       } else {
>         out.unrecognised.push_back({origin, {}});
>       }
>     }
>   }
>   return out;
> }
>
> }  // namespace fg::feature
> ```
<!-- context:end -->

## Connections
- [[Checker]] - `contains` [EXTRACTED]
- [[L11 every face of the shape is in a feature or listed as unrecognised; an import starts with every face unrecognised; recognition is not built]] - `rationale_for` [INFERRED]
- [[L4 a face is looked at by sampling the field (20,000 seeded points per primitive, 72 sectors of 5 degrees); an opening narrower than 10 degrees can be missed]] - `rationale_for` [INFERRED]
- [[L5 not checked is a state of its own and is never reported as ok]] - `rationale_for` [INFERRED]
- [[LeafTally]] - `contains` [EXTRACTED]
- [[Numbers_3]] - `imports` [EXTRACTED]
- [[One static library, fieldgeom, with sources grouped by module; the layering test, not separate targets, checks which module may include which]] - `references` [EXTRACTED]
- [[Tally_2]] - `contains` [EXTRACTED]
- [[algorithm]] - `imports` [EXTRACTED]
- [[check_7]] - `imports` [EXTRACTED]
- [[check()_3]] - `contains` [EXTRACTED]
- [[cmath]] - `imports` [EXTRACTED]
- [[coverage()]] - `contains` [EXTRACTED]
- [[evaluator.h]] - `imports` [EXTRACTED]
- [[face_count()_1]] - `contains` [EXTRACTED]
- [[face_exists()]] - `contains` [EXTRACTED]
- [[face_set.h]] - `imports` [EXTRACTED]
- [[face_text()]] - `contains` [EXTRACTED]
- [[finite()_1]] - `contains` [EXTRACTED]
- [[has_axis()]] - `contains` [EXTRACTED]
- [[is_primitive()_2]] - `contains` [EXTRACTED]
- [[map_21]] - `imports` [EXTRACTED]
- [[node_text()]] - `contains` [EXTRACTED]
- [[nodes_under()]] - `contains` [EXTRACTED]
- [[note()]] - `contains` [EXTRACTED]
- [[primitive.h]] - `imports` [EXTRACTED]
- [[random]] - `imports` [EXTRACTED]
- [[rank()]] - `contains` [EXTRACTED]
- [[sample_leaf()]] - `contains` [EXTRACTED]
- [[set_12]] - `imports` [EXTRACTED]
- [[shape_of()_2]] - `contains` [EXTRACTED]
- [[state_name()]] - `contains` [EXTRACTED]
- [[utility]] - `imports` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_334
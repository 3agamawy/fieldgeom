---
source_file: "src/compile/compile.cpp"
type: "code"
community: "Community 27"
location: "L1"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_27
---

# compile.cpp

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

File [src/compile/compile.cpp](vscode://file/C:/Users/3agamawy/fieldgeom/src/compile/compile.cpp) · 692 lines

Recent commits:

- 2026-12-11 · `203cdb1b1` · Phase 2, first milestone: the first cut, stock states, frames, and limits of memory and time
- 2026-12-11 · `e7fd5d6b8` · Phase 1.5: three surface paths, scan read-outs, curvature, making checks, round features and their edits
- 2026-12-11 · `1777200ea` · Phase 1 up to Gate 1: steps 1 to 7, shapes in Python, viewer sizes, five planned steps
- 2026-12-08 · `71b6088db` · A solid whose surface passes through itself is read as one body
- 2026-12-05 · `50a34c568` · compile: an imported solid is a leaf of a program
- 2026-12-05 · `f6b0b014f` · compile: the graph becomes leaves and a tape

Opening comment:

```cpp
// Sign convention: NEGATIVE inside (union = min). Units: millimetres.
```

> [!abstract]- Full source (692 lines)
> ```cpp
> // Sign convention: NEGATIVE inside (union = min). Units: millimetres.
> #include "fieldgeom/compile/program.h"
>
> #include <algorithm>
> #include <cmath>
> #include <cstdio>
> #include <limits>
> #include <map>
> #include <span>
> #include <string>
>
> #include "fieldgeom/brep/face_set.h"
> #include "fieldgeom/core/sha256.h"
>
> namespace fg::compile {
> namespace {
>
> using graph::Graph;
> using graph::Kind;
> using graph::Node;
> using graph::NodeId;
>
> // The axes of a Transform given as a frame must be this close to unit length and perpendicular.
> constexpr double kFrameTolerance = 1e-9;
>
> // The first seven leaf kinds are the seven primitive shapes, in the same order.
> static_assert(static_cast<int>(LeafKind::Torus) == static_cast<int>(prim::Shape::Torus));
> static_assert(static_cast<int>(Kind::Torus) == static_cast<int>(prim::Shape::Torus));
> prim::Shape shape_of(LeafKind k) { return static_cast<prim::Shape>(k); }
> bool is_primitive(LeafKind k) { return static_cast<int>(k) <= static_cast<int>(LeafKind::Torus); }
>
> std::string number(double x) {
>   char buffer[40];
>   std::snprintf(buffer, sizeof buffer, "%.17g", x);
>   return buffer;
> }
> std::string describe(const Node& n) {
>   std::string s = std::string(graph::kind_name(n.kind)) + " #" + std::to_string(n.id.v);
>   if (!n.name.empty()) {
>     s += " \"" + n.name + "\"";
>   }
>   return s;
> }
>
> // The names of a primitive's numbers as the graph gives them, and whether 0 is allowed.
> struct Size {
>   std::string_view name;
>   bool zero_ok = false;
> };
> constexpr Size kSphere[] = {{"diameter"}};
> constexpr Size kBox[] = {{"size along x"}, {"size along y"}, {"size along z"}};
> constexpr Size kCylinder[] = {{"diameter"}, {"height"}};
> constexpr Size kCapsule[] = {{"diameter"}, {"length", true}};
> constexpr Size kCone[] = {
>     {"diameter at the z- end", true}, {"diameter at the z+ end", true}, {"height"}};
> constexpr Size kTorus[] = {{"ring diameter"}, {"tube diameter"}};
> std::span<const Size> sizes_of(Kind k) {
>   switch (k) {
>     case Kind::Sphere:
>       return kSphere;
>     case Kind::Box:
>       return kBox;
>     case Kind::Cylinder:
>       return kCylinder;
>     case Kind::Capsule:
>       return kCapsule;
>     case Kind::Cone:
>       return kCone;
>     case Kind::Torus:
>       return kTorus;
>     default:
>       return {};
>   }
> }
>
> // What is known on the way down to a leaf: the map from world coordinates to the coordinates the
> // current node works in, and the nodes that made it.
> struct Context {
>   bool identity = true;
>   IAffine to_local;
>   Interval scale{1.0};  // the product of the Scale factors above
>   std::vector<NodeId> path;
> };
>
> // A point of a leaf's own frame, in world coordinates: the solution x of M x + c = q. With
> // transpose(M) M = g (I + E), x is transpose(M) (q - c) / g, off by at most `back` times its
> // length.
> IVec3 to_world(const Placement& place, const IVec3& q) {
>   if (place.identity) {
>     return q;
>   }
>   const IVec3 y = place.to_local.transposed(q - place.to_local.c);
>   const Interval g(place.g);
>   const IVec3 x{y.x / g, y.y / g, y.z / g};
>   return inflate(x, (Interval(place.back) * norm(y) / g).hi());
> }
>
> // Fills in how distances and points carry over. False when the map is too far from a rotation
> // with a uniform scale for that to mean anything.
> bool finish_placement(Placement& place) {
>   if (place.identity) {
>     return true;
>   }
>   const auto& m = place.to_local.m;
>   Interval gram[3][3];
>   for (int i = 0; i < 3; ++i) {
>     for (int j = 0; j < 3; ++j) {
>       gram[i][j] = m[0][i] * m[0][j] + m[1][i] * m[1][j] + m[2][i] * m[2][j];
>     }
>   }
>   const double g = (gram[0][0].mid() + gram[1][1].mid() + gram[2][2].mid()) / 3.0;
>   Interval off(0.0);
>   for (int i = 0; i < 3; ++i) {
>     for (int j = 0; j < 3; ++j) {
>       off += sqr(gram[i][j] - Interval(i == j ? g : 0.0));
>     }
>   }
>   // Every singular value s of M has |s^2 - g| <= rho.
>   const double rho = sqrt(off).hi();
>   if (!(g > 0.0) || !(rho < 0.25 * g)) {
>     return false;
>   }
>   place.g = g;
>   place.stretch = Interval(1.0) / sqrt(Interval(detail::down(g - rho), detail::up(g + rho)));
>   const Interval e = Interval(rho) / Interval(g);
>   place.back = (e / (Interval(1.0) - e)).hi();
>   return true;
> }
>
> Box3 intersection(const Box3& a, const Box3& b) {
>   return {{std::max(a.lo.x, b.lo.x), std::max(a.lo.y, b.lo.y), std::max(a.lo.z, b.lo.z)},
>           {std::min(a.hi.x, b.hi.x), std::min(a.hi.y, b.hi.y), std::min(a.hi.z, b.hi.z)}};
> }
>
> // The position of a result on the tape, and a world box that contains the solid it stands for.
> struct Slot {
>   std::uint32_t at = 0;
>   Box3 box = Box3::everything();
> };
>
> class Lowering {
>  public:
>   Lowering(const Graph& g, const Resources& resources, const Sweeps& sweeps, Program& out,
>            std::vector<Diagnostic>& d)
>       : g_(g), resources_(resources), sweeps_(sweeps), out_(out), diagnostics_(d) {
>     out_.instances.push_back({});
>     instance_index_.emplace(std::vector<NodeId>{}, 0U);
>   }
>
>   // The placements of an earlier compile keep their numbers: new ones are numbered after them.
>   void keep(std::span<const InstanceInfo> placements) {
>     for (const InstanceInfo& known : placements) instance_of(known.path);
>   }
>
>   Slot lower(NodeId id, const Context& ctx) {
>     const Node& n = *g_.find(id);
>     switch (n.kind) {
>       case Kind::Plane:
>       case Kind::Sphere:
>       case Kind::Box:
>       case Kind::Cylinder:
>       case Kind::Capsule:
>       case Kind::Cone:
>       case Kind::Torus:
>         return primitive(n, ctx);
>       case Kind::FaceSet:
>         return face_set(n, ctx);
>       case Kind::Transform: {
>         Context inner = ctx;
>         inner.identity = false;
>         inner.path.push_back(id);
>         IAffine step;
>         if (!transform_of(n, step)) {
>           return lower(n.inputs[0], inner);
>         }
>         inner.to_local = then(ctx.to_local, step);
>         return lower(n.inputs[0], inner);
>       }
>       case Kind::Scale: {
>         const double s = g_.value(n.args[0]);
>         Context inner = ctx;
>         inner.identity = false;
>         inner.path.push_back(id);
>         inner.to_local = then_divide(ctx.to_local, s);
>         inner.scale = ctx.scale * Interval(s);
>         return lower(n.inputs[0], inner);
>       }
>       case Kind::Union:
>       case Kind::Intersection:
>       case Kind::Difference: {
>         const std::vector<NodeId> in = g_.active_inputs(n);
>         Slot acc = lower(in[0], ctx);
>         for (std::size_t i = 1; i < in.size(); ++i) {
>           Slot next = lower(in[i], ctx);
>           if (n.kind == Kind::Difference) {
>             next = negate(next);
>           }
>           acc = n.kind == Kind::Union ? emit(Op::Min, acc, next, hull(acc.box, next.box))
>                                       : emit(Op::Max, acc, next, intersection(acc.box, next.box));
>         }
>         return acc;
>       }
>       case Kind::Complement:
>         return negate(lower(n.inputs[0], ctx));
>       case Kind::Offset: {
>         const Slot a = lower(n.inputs[0], ctx);
>         const double r = g_.value(n.args[0]);
>         if (r == 0.0) {
>           return a;
>         }
>         const Interval world = Interval(r) * ctx.scale;
>         Box3 box = a.box;
>         if (r > 0.0) {
>           box = inflate(IVec3(a.box), world.hi()).box();
>         }
>         out_.tape.push_back({Op::Offset, a.at, 0, world});
>         return {static_cast<std::uint32_t>(out_.tape.size() - 1), box};
>       }
>       case Kind::Sweep:
>         return sweep(n, ctx);
>       case Kind::Profile2D:
>       case Kind::Revolve:
>         break;  // validate has rejected these
>     }
>     return {};
>   }
>
>  private:
>   void error(const Node& n, std::string_view code, std::string message, std::string effect) {
>     Diagnostic d;
>     d.severity = Severity::Error;
>     d.code = std::string(code);
>     d.entity_id = n.id.v;
>     d.entity_type = std::string(graph::kind_name(n.kind));
>     d.message = std::move(message);
>     d.effect = std::move(effect);
>     diagnostics_.push_back(std::move(d));
>   }
>
>   Slot emit(Op op, const Slot& a, const Slot& b, const Box3& box) {
>     out_.tape.push_back({op, a.at, b.at, Interval(0.0)});
>     return {static_cast<std::uint32_t>(out_.tape.size() - 1), box};
>   }
>   Slot negate(const Slot& a) {
>     out_.tape.push_back({Op::Neg, a.at, 0, Interval(0.0)});
>     return {static_cast<std::uint32_t>(out_.tape.size() - 1), Box3::everything()};
>   }
>
>   // The map from the coordinates a Transform node sits in to those of its input.
>   bool transform_of(const Node& n, IAffine& out) {
>     double v[12];
>     for (std::size_t i = 0; i < n.args.size(); ++i) {
>       v[i] = g_.value(n.args[i]);
>     }
>     if (n.args.size() == 3) {
>       out = IAffine{};
>       out.c = IVec3(Vec3{-v[0], -v[1], -v[2]});
>       return true;
>     }
>     const Frame3 frame{
>         {v[0], v[1], v[2]}, {v[3], v[4], v[5]}, {v[6], v[7], v[8]}, {v[9], v[10], v[11]}};
>     const double off = orthonormality_error(frame);
>     if (!(off <= kFrameTolerance)) {
>       error(n, "compile.frame",
>             describe(n) +
>                 ": its three axes must have length 1 and be perpendicular to each "
>                 "other, but they are off by " +
>                 number(off),
>             "The shape cannot be built. Give the axes with full precision.");
>       return false;
>     }
>     out = world_to_frame(frame);
>     return true;
>   }
>
>   // The same numbers as a search of the list from its start would give, without the search: an
>   // assembly of very many occurrences would spend its time there.
>   std::uint32_t instance_of(const std::vector<NodeId>& path) {
>     const auto [at, fresh] =
>         instance_index_.try_emplace(path, static_cast<std::uint32_t>(out_.instances.size()));
>     if (fresh) {
>       out_.instances.push_back(InstanceInfo{path});
>     }
>     return at->second;
>   }
>
>   // Reads a primitive's numbers and turns them into the kernel's: radii and half sizes.
>   bool sizes(const Node& n, prim::Params& k) {
>     double v[4] = {0.0, 0.0, 0.0, 0.0};
>     for (std::size_t i = 0; i < n.args.size(); ++i) {
>       v[i] = g_.value(n.args[i]);
>     }
>     if (n.kind == Kind::Plane) {
>       k = {v[0], v[1], v[2], v[3]};
>     } else {
>       const std::span<const Size> names = sizes_of(n.kind);
>       for (std::size_t i = 0; i < names.size(); ++i) {
>         if (!(v[i] > 0.0 || (names[i].zero_ok && v[i] == 0.0))) {
>           error(n, "compile.size",
>                 describe(n) + ": the " + std::string(names[i].name) + " must be " +
>                     (names[i].zero_ok ? "0 or more" : "greater than 0") + ", but it is " +
>                     number(v[i]),
>                 "The shape cannot be built.");
>           return false;
>         }
>         k[i] = 0.5 * v[i];
>       }
>       if (n.kind == Kind::Cone && v[0] == 0.0 && v[1] == 0.0) {
>         error(n, "compile.size", describe(n) + ": the two diameters must not both be 0",
>               "The shape cannot be built.");
>         return false;
>       }
>       if (n.kind == Kind::Torus && !(v[1] < v[0])) {
>         error(n, "compile.size",
>               describe(n) +
>                   ": the tube diameter must be smaller than the ring diameter, but "
>                   "they are " +
>                   number(v[1]) + " and " + number(v[0]),
>               "The shape cannot be built.");
>         return false;
>       }
>     }
>     const std::string kernel = prim::check(static_cast<prim::Shape>(n.kind), k);
>     if (!kernel.empty()) {
>       error(n, "compile.size", describe(n) + ": " + kernel, "The shape cannot be built.");
>       return false;
>     }
>     return true;
>   }
>
>   Slot primitive(const Node& n, const Context& ctx) {
>     Leaf leaf;
>     leaf.kind = static_cast<LeafKind>(n.kind);
>     leaf.source = n.id;
>     leaf.instance = instance_of(ctx.path);
>     leaf.place.identity = ctx.identity;
>     leaf.place.to_local = ctx.to_local;
>     const bool sized = sizes(n, leaf.params);
>     if (!finish_placement(leaf.place)) {
>       error(n, "compile.placement",
>             describe(n) +
>                 ": the transforms above it do not add up to a rotation, a move and a "
>                 "uniform scale",
>             "The shape cannot be built.");
>       return {};
>     }
>     if (!sized) {
>       return {};
>     }
>     leaf.bounds = world_box(leaf.place, prim::bounds(shape_of(leaf.kind), leaf.params));
>     return push(leaf);
>   }
>
>   // An imported solid: the node names it by its content hash, and `resources_` supplies it.
>   Slot face_set(const Node& n, const Context& ctx) {
>     Leaf leaf;
>     leaf.kind = LeafKind::FaceSet;
>     leaf.source = n.id;
>     leaf.instance = instance_of(ctx.path);
>     leaf.place.identity = ctx.identity;
>     leaf.place.to_local = ctx.to_local;
>     if (!finish_placement(leaf.place)) {
>       error(n, "compile.placement",
>             describe(n) +
>                 ": the transforms above it do not add up to a rotation, a move and a "
>                 "uniform scale",
>             "The shape cannot be built.");
>       return {};
>     }
>     const graph::ResourceId& id = n.resources[0];
>     const std::string name = to_hex(id.hash).substr(0, 12);
>     std::shared_ptr<const brep::FaceSet> set = resources_ ? resources_(id) : nullptr;
>     if (set == nullptr) {
>       error(n, "compile.resource",
>             describe(n) + ": the imported solid it names (" + name + "...) was not supplied",
>             "The shape cannot be built. Import the file the solid came from again.");
>       return {};
>     }
>     const brep::FaceSetInfo& info = set->info();
>     if (info.id != id.hash) {
>       error(n, "compile.resource",
>             describe(n) + ": the solid supplied for " + name + "... is another one (" +
>                 to_hex(info.id).substr(0, 12) + "...)",
>             "The shape cannot be built.");
>       return {};
>     }
>     if (g_.value(n.args[0]) != 0.0 &&
>         (info.bound_only != 0 || info.unbounded != 0 || !info.closed || info.crossing)) {
>       error(n, "compile.face_set",
>             describe(n) + ": it is stated to be exact, but " +
>                 (!info.closed    ? std::string("its solid is not closed")
>                  : info.crossing ? std::string("its surface passes through itself")
>                                  : std::to_string(info.bound_only + info.unbounded) + " of its " +
>                                        std::to_string(info.faces) + " faces are not evaluated"),
>             "The shape cannot be built. State the solid as not exact.");
>       return {};
>     }
>     const auto known = std::find(out_.face_sets.begin(), out_.face_sets.end(), set);
>     leaf.resource = static_cast<std::uint32_t>(known - out_.face_sets.begin());
>     if (known == out_.face_sets.end()) {
>       out_.face_sets.push_back(std::move(set));
>     }
>     leaf.bounds = world_box(leaf.place, info.bounds);
>     return push(leaf);
>   }
>
>   // The solid a tool sweeps along its moves: the node names it by its hash, and `sweeps_`
>   // supplies it.
>   Slot sweep(const Node& n, const Context& ctx) {
>     Leaf leaf;
>     leaf.kind = LeafKind::Sweep;
>     leaf.source = n.id;
>     leaf.instance = instance_of(ctx.path);
>     leaf.place.identity = ctx.identity;
>     leaf.place.to_local = ctx.to_local;
>     if (!finish_placement(leaf.place)) {
>       error(n, "compile.placement",
>             describe(n) +
>                 ": the transforms above it do not add up to a rotation, a move and a "
>                 "uniform scale",
>             "The shape cannot be built.");
>       return {};
>     }
>     const graph::ResourceId& id = n.resources[0];
>     std::shared_ptr<const sweep::Swept> swept = sweeps_ ? sweeps_(id) : nullptr;
>     if (swept == nullptr || swept->id() != id.hash) {
>       error(n, "compile.resource",
>             describe(n) + ": the swept solid it names (" + to_hex(id.hash).substr(0, 12) +
>                 "...) was not supplied",
>             "The shape cannot be built.");
>       return {};
>     }
>     const auto known = std::find(out_.sweeps.begin(), out_.sweeps.end(), swept);
>     leaf.resource = static_cast<std::uint32_t>(known - out_.sweeps.begin());
>     leaf.bounds = world_box(leaf.place, swept->bounds());
>     if (known == out_.sweeps.end()) {
>       out_.sweeps.push_back(std::move(swept));
>     }
>     return push(leaf);
>   }
>
>   // A world box around a box of the leaf's own frame.
>   static Box3 world_box(const Placement& place, const Box3& own) {
>     Box3 out = Box3::everything();
>     if (own.is_finite()) {
>       for (int corner = 0; corner < 8; ++corner) {
>         const Vec3 q{(corner & 1) != 0 ? own.hi.x : own.lo.x,
>                      (corner & 2) != 0 ? own.hi.y : own.lo.y,
>                      (corner & 4) != 0 ? own.hi.z : own.lo.z};
>         const Box3 at = to_world(place, IVec3(q)).box();
>         out = corner == 0 ? at : hull(out, at);
>       }
>     }
>     return out;
>   }
>   Slot push(const Leaf& leaf) {
>     out_.leaves.push_back(leaf);
>     out_.tape.push_back(
>         {Op::Leaf, static_cast<std::uint32_t>(out_.leaves.size() - 1), 0, Interval(0.0)});
>     return {static_cast<std::uint32_t>(out_.tape.size() - 1), leaf.bounds};
>   }
>
>   const Graph& g_;
>   const Resources& resources_;
>   const Sweeps& sweeps_;
>   Program& out_;
>   std::vector<Diagnostic>& diagnostics_;
>   std::map<std::vector<NodeId>, std::uint32_t> instance_index_;  // of out_.instances
> };
>
> // Every surface must have a name that fits the provenance record (fieldgeom/core/patch_id.h). A
> // shape beyond its limits is refused here, so that no record is ever cut short. One diagnostic for
> // each kind of limit, at the first leaf that is beyond it.
> void check_identity(const Graph& g, const Program& program, std::vector<Diagnostic>& found) {
>   bool said[3] = {false, false, false};
>   const auto refuse = [&](int which, NodeId at, const std::string& what, std::uint64_t is,
>                           std::uint64_t most) {
>     if (said[which]) return;
>     said[which] = true;
>     Diagnostic d;
>     d.severity = Severity::Error;
>     d.code = "identity.limit";
>     d.entity_id = at.v;
>     if (const Node* n = g.find(at)) d.entity_type = std::string(graph::kind_name(n->kind));
>     d.message = what + " is " + std::to_string(is) +
>                 ", and the identity of a surface holds at most " + std::to_string(most);
>     d.effect = "The shape is not compiled: its surfaces could not all be told apart.";
>     found.push_back(std::move(d));
>   };
>   const auto check = [&](NodeId at, std::uint64_t node, std::uint64_t faces,
>                          std::uint64_t instance) {
>     if (node > PatchId::kMaxOp)
>       refuse(0, at, "the id of a node that owns a surface", node, PatchId::kMaxOp);
>     // The largest face number says "no face", so there is room for one face less.
>     if (faces > PatchId::kNoFace)
>       refuse(1, at, "the number of faces of one solid's model", faces, PatchId::kNoFace);
>     if (instance > PatchId::kMaxParent) {
>       refuse(2, at, "the number of placements", instance, PatchId::kMaxParent);
>     }
>   };
>   for (const Leaf& leaf : program.leaves) {
>     std::uint64_t faces = 0;
>     if (leaf.kind == LeafKind::FaceSet && leaf.resource < program.face_sets.size() &&
>         program.face_sets[leaf.resource] != nullptr) {
>       faces = program.face_sets[leaf.resource]->info().model_faces;
>     }
>     if (leaf.kind == LeafKind::Sweep && leaf.resource < program.sweeps.size()) {
>       // The record of a swept surface holds the move, the stage of the tool and the sweep.
>       const sweep::Swept& swept = *program.sweeps[leaf.resource];
>       if (swept.moves().size() > PatchId::kMaxOp + 1) {
>         refuse(0, leaf.source, "the number of moves of one sweep", swept.moves().size(),
>                PatchId::kMaxOp + 1);
>       }
>       if (swept.tool().stages.size() > kSweepStages) {
>         refuse(1, leaf.source, "the number of stages of one tool", swept.tool().stages.size(),
>                kSweepStages);
>       }
>       if (leaf.resource > PatchId::kMaxParent) {
>         refuse(2, leaf.source, "the number of sweeps", leaf.resource, PatchId::kMaxParent);
>       }
>       continue;
>     }
>     check(leaf.source, leaf.source.v, faces, leaf.instance);
>     if (leaf.from != nullptr) {
>       for (const FaceFrom& from : *leaf.from) {
>         check(leaf.source, from.source.v, std::uint64_t{from.face} + 1, from.instance);
>       }
>     }
>   }
> }
>
> // The leaf's own-frame box that contains the image of a world box.
> IVec3 to_own(const Placement& place, const IVec3& world) {
>   return place.identity ? world : place.to_local.apply(world);
> }
>
> }  // namespace
>
> Compiled compile(const Graph& graph, NodeId root, const Resources& resources,
>                  std::span<const InstanceInfo> placements, const Sweeps& sweeps) {
>   Compiled result;
>   result.diagnostics = graph.validate(root);
>   if (!result.diagnostics.empty()) {
>     return result;
>   }
>   auto program = std::make_shared<Program>();
>   Lowering lowering(graph, resources, sweeps, *program, result.diagnostics);
>   lowering.keep(placements);
>   const Slot top = lowering.lower(root, Context{});
>   if (!result.diagnostics.empty()) {
>     return result;
>   }
>   check_identity(graph, *program, result.diagnostics);
>   if (!result.diagnostics.empty()) {
>     return result;
>   }
>   program->root_class = graph.classify(root);
>   program->bounds = top.box;
>   result.program = std::move(program);
>   return result;
> }
>
> LeafSample leaf_eval(const Program& program, std::uint32_t index, const Vec3& p) {
>   const Leaf& leaf = program.leaves[index];
>   LeafSample out;
>   const Placement& place = leaf.place;
>   if (leaf.kind == LeafKind::FaceSet) {
>     // The solid is asked at one point of its own frame: the middle of the box the world point
>     // maps into. A distance changes by at most 1 per mm, so the rest of that box (the rounding
>     // of the placement) widens the value by its radius.
>     const IVec3 own = to_own(place, IVec3(p));
>     const brep::FaceSetSample s = program.face_sets[leaf.resource]->eval(own.mid());
>     out.face = s.face;
>     out.lower_ok = s.lower_ok;
>     out.upper_ok = s.upper_ok;
>     out.has_closest = s.has_closest;
>     if (place.identity) {
>       out.value = s.value;
>       out.closest = s.closest;
>       out.gradient = s.gradient;
>       return out;
>     }
>     const double spread = rad(own);
>     out.value = (s.value + Interval(-spread, spread)) * place.stretch;
>     out.closest = to_world(place, s.closest);
>     const IVec3 turned = place.to_local.transposed(IVec3(s.gradient));
>     IVec3 unit;
>     out.gradient = direction(turned, unit) ? unit.mid() : s.gradient;
>     return out;
>   }
>   if (leaf.kind == LeafKind::Sweep) {
>     // Asked at one point of its own frame, as an imported solid is: the middle of the box the
>     // world point maps into, and the rest of that box widens the value by its radius.
>     const IVec3 own = to_own(place, IVec3(p));
>     const sweep::SweptSample s = program.sweeps[leaf.resource]->eval(own.mid());
>     out.face = s.stage * kSweepMoves + s.move;
>     out.lower_ok = s.lower_ok;
>     out.upper_ok = s.upper_ok;
>     out.has_closest = s.has_closest;
>     if (place.identity) {
>       out.value = s.value;
>       out.closest = s.closest;
>       out.gradient = s.gradient;
>       return out;
>     }
>     const double spread = rad(own);
>     out.value = (s.value + Interval(-spread, spread)) * place.stretch;
>     out.closest = to_world(place, s.closest);
>     const IVec3 turned = place.to_local.transposed(IVec3(s.gradient));
>     IVec3 unit;
>     out.gradient = direction(turned, unit) ? unit.mid() : s.gradient;
>     return out;
>   }
>   if (!is_primitive(leaf.kind)) {
>     out.value = Interval::entire();
>     out.lower_ok = out.upper_ok = out.has_closest = false;
>     return out;
>   }
>   const prim::Sample s = prim::eval(shape_of(leaf.kind), leaf.params, to_own(place, IVec3(p)));
>   out.face = s.face;
>   if (place.identity) {
>     out.value = s.value;
>     out.closest = s.closest;
>     out.gradient = s.gradient;
>     return out;
>   }
>   out.value = s.value * place.stretch;
>   out.closest = to_world(place, s.closest);
>   // The gradient of f(M p + c) is transpose(M) times the gradient of f.
>   const IVec3 turned = place.to_local.transposed(IVec3(s.gradient));
>   IVec3 unit;
>   out.gradient = direction(turned, unit) ? unit.mid() : s.gradient;
>   return out;
> }
>
> LeafRange leaf_range(const Program& program, std::uint32_t index, const IVec3& box) {
>   const Leaf& leaf = program.leaves[index];
>   LeafRange out;
>   const Placement& place = leaf.place;
>   if (leaf.kind == LeafKind::FaceSet) {
>     // The distance at the middle of the box, give or take the way to its farthest point. That
>     // holds for the true distance whatever the solid is made of, but only when the middle has a
>     // certified answer: otherwise nothing is said about the box.
>     out.value = Interval::entire();
>     out.lower_ok = out.upper_ok = false;
>     const IVec3 own = to_own(place, box);
>     const double reach = rad(own);
>     if (!std::isfinite(reach)) {
>       return out;
>     }
>     const brep::FaceSetSample s = program.face_sets[leaf.resource]->eval(own.mid());
>     if (s.lower_ok || s.upper_ok) {
>       // An answer may hold on one side only, where a surface passes through itself.
>       const Interval near = (s.value + Interval(-reach, reach)) * place.stretch;
>       constexpr double kInf = std::numeric_limits<double>::infinity();
>       out.value = Interval(s.lower_ok ? near.lo() : -kInf, s.upper_ok ? near.hi() : kInf);
>       out.lower_ok = s.lower_ok;
>       out.upper_ok = s.upper_ok;
>     }
>     return out;
>   }
>   if (leaf.kind == LeafKind::Sweep) {
>     // The value encloses the field over the box on both ends. Which end also bounds the true
>     // distance is what the two marks say.
>     const sweep::SweptRange r = program.sweeps[leaf.resource]->range(to_own(place, box));
>     out.value = place.identity ? r.value : r.value * place.stretch;
>     out.lower_ok = r.lower_ok;
>     out.upper_ok = r.upper_ok;
>     return out;
>   }
>   if (!is_primitive(leaf.kind)) {
>     out.value = Interval::entire();
>     out.lower_ok = out.upper_ok = false;
>     return out;
>   }
>   const prim::Shape shape = shape_of(leaf.kind);
>   // First enclosure: the formula evaluated on the box.
>   out.value = prim::range(shape, leaf.params, to_own(place, box)) * place.stretch;
>   // Second: the value at the middle, give or take the distance to the farthest point of the box.
>   // A distance changes by at most 1 per mm. This one does not get worse when the leaf is turned.
>   const double reach = rad(box);
>   if (reach > 0.0 && std::isfinite(reach)) {
>     const Interval middle =
>         prim::range(shape, leaf.params, to_own(place, IVec3(box.mid()))) * place.stretch;
>     const Interval around = middle + Interval(-reach, reach);
>     out.value =
>         Interval(std::max(out.value.lo(), around.lo()), std::min(out.value.hi(), around.hi()));
>   }
>   return out;
> }
>
> }  // namespace fg::compile
> ```
<!-- context:end -->

## Connections
- [[Context_1]] - `contains` [EXTRACTED]
- [[Limits]] - `imports` [EXTRACTED]
- [[Lowering]] - `contains` [EXTRACTED]
- [[Size]] - `contains` [EXTRACTED]
- [[Slot_1]] - `contains` [EXTRACTED]
- [[algorithm]] - `imports` [EXTRACTED]
- [[check_identity()]] - `contains` [EXTRACTED]
- [[cmath]] - `imports` [EXTRACTED]
- [[compile()]] - `contains` [EXTRACTED]
- [[cstdio]] - `imports` [EXTRACTED]
- [[describe()_1]] - `contains` [EXTRACTED]
- [[face_set.h]] - `imports` [EXTRACTED]
- [[finish_placement()]] - `contains` [EXTRACTED]
- [[intersection()]] - `contains` [EXTRACTED]
- [[is_primitive()_1]] - `contains` [EXTRACTED]
- [[leaf_eval()]] - `contains` [EXTRACTED]
- [[leaf_range()]] - `contains` [EXTRACTED]
- [[map_21]] - `imports` [EXTRACTED]
- [[number()_7]] - `contains` [EXTRACTED]
- [[program.h]] - `imports` [EXTRACTED]
- [[sha256.h]] - `imports` [EXTRACTED]
- [[shape_of()_1]] - `contains` [EXTRACTED]
- [[sizes_of()]] - `contains` [EXTRACTED]
- [[span_51]] - `imports` [EXTRACTED]
- [[string_148]] - `imports` [EXTRACTED]
- [[to_own()]] - `contains` [EXTRACTED]
- [[to_world()]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_27
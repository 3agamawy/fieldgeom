---
source_file: "include/fieldgeom/graph/graph.h"
type: "code"
community: "Community 185"
location: "L1"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_185
---

# graph.h

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

File [include/fieldgeom/graph/graph.h](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/graph/graph.h) · 169 lines

Recent commits:

- 2026-12-11 · `203cdb1b1` · Phase 2, first milestone: the first cut, stock states, frames, and limits of memory and time
- 2026-12-11 · `1777200ea` · Phase 1 up to Gate 1: steps 1 to 7, shapes in Python, viewer sizes, five planned steps
- 2026-12-05 · `b303582da` · feature layer: features over the graph, edits as commands, a state for every feature
- 2026-12-05 · `bd78b524d` · graph: the shape file, a graph saved as JSON and read back strictly
- 2026-12-05 · `563f9c527` · graph: the field graph with distance classes and validation

Opening comment:

```cpp
// Sign convention: NEGATIVE inside (union = min). Units: millimetres.
//
// The field graph: the design model. Nodes are primitives, imported solids, placements and
// Booleans; sizes are numbers or named parameters. A Graph is a value: an edit gives a new graph
// and the old one stays valid. This module is pure data. It knows nothing about how a node is
// evaluated (that is fieldgeom/compile and fieldgeom/eval).
//
// What each kind of node takes. Every round size is a DIAMETER, every other size a full length,
// because those are the numbers a drawing gives and a named parameter can then be used directly.
//
//   kind          inputs  numbers
//   Plane         0       normal x, y, z; offset. Points with dot(normal, p) <= offset are inside
//   Sphere        0       diameter. Centred on the origin, like every primitive
//   Box           0       size along x, y, z
//   Cylinder      0       diameter, height. Axis z
//   Capsule       0       diameter, length between the centres of its two round ends. Axis z
//   Cone          0       diameter at the z- end, diameter at the z+ end, height. 0 gives a tip
//   Torus         0       diameter of the ring's centre circle, diameter of the tube. Axis z
//   FaceSet       0       exact (1 or 0), and one resource: an imported solid
//   Transform     1       3 numbers: move by (x, y, z). 12 numbers: origin, then the x, y and z
//                         axes of the frame the input is placed in (unit length, perpendicular)
//   Scale         1       factor, above 0, about the origin
//   Union         1+      none
//   Intersection  1+      none
//   Difference    2+      none. The first input minus all the others
//   Complement    1       none. Inside and outside swapped
//   Offset        1       distance. Above 0 grows the shape, below 0 shrinks it
//
//   Sweep         0       none, and one resource: the solid a tool sweeps along its moves
// Profile2D and Revolve are reserved and not accepted yet. A Sweep is accepted in a graph, and in
```

> [!abstract]- Full source (169 lines)
> ```cpp
> // Sign convention: NEGATIVE inside (union = min). Units: millimetres.
> //
> // The field graph: the design model. Nodes are primitives, imported solids, placements and
> // Booleans; sizes are numbers or named parameters. A Graph is a value: an edit gives a new graph
> // and the old one stays valid. This module is pure data. It knows nothing about how a node is
> // evaluated (that is fieldgeom/compile and fieldgeom/eval).
> //
> // What each kind of node takes. Every round size is a DIAMETER, every other size a full length,
> // because those are the numbers a drawing gives and a named parameter can then be used directly.
> //
> //   kind          inputs  numbers
> //   Plane         0       normal x, y, z; offset. Points with dot(normal, p) <= offset are inside
> //   Sphere        0       diameter. Centred on the origin, like every primitive
> //   Box           0       size along x, y, z
> //   Cylinder      0       diameter, height. Axis z
> //   Capsule       0       diameter, length between the centres of its two round ends. Axis z
> //   Cone          0       diameter at the z- end, diameter at the z+ end, height. 0 gives a tip
> //   Torus         0       diameter of the ring's centre circle, diameter of the tube. Axis z
> //   FaceSet       0       exact (1 or 0), and one resource: an imported solid
> //   Transform     1       3 numbers: move by (x, y, z). 12 numbers: origin, then the x, y and z
> //                         axes of the frame the input is placed in (unit length, perpendicular)
> //   Scale         1       factor, above 0, about the origin
> //   Union         1+      none
> //   Intersection  1+      none
> //   Difference    2+      none. The first input minus all the others
> //   Complement    1       none. Inside and outside swapped
> //   Offset        1       distance. Above 0 grows the shape, below 0 shrinks it
> //
> //   Sweep         0       none, and one resource: the solid a tool sweeps along its moves
> // Profile2D and Revolve are reserved and not accepted yet. A Sweep is accepted in a graph, and in
> // no shape file yet (graph/shape.h).
> #pragma once
>
> #include <array>
> #include <compare>
> #include <cstdint>
> #include <initializer_list>
> #include <span>
> #include <string>
> #include <string_view>
> #include <variant>
> #include <vector>
>
> #include "fieldgeom/core/diagnostic.h"
> #include "fieldgeom/core/distance_class.h"
>
> namespace fg::graph {
>
> // Ids are given out once, in increasing order, and never reused, so they survive edits.
> struct NodeId {
>   std::uint64_t v = 0;
>   friend constexpr auto operator<=>(const NodeId&, const NodeId&) = default;
> };
> struct ParamId {
>   std::uint64_t v = 0;
>   friend constexpr auto operator<=>(const ParamId&, const ParamId&) = default;
> };
> // The content hash of a blob kept outside the graph, such as an imported solid.
> struct ResourceId {
>   std::array<std::uint8_t, 32> hash{};
>   friend constexpr auto operator<=>(const ResourceId&, const ResourceId&) = default;
> };
> // A number, or a named parameter that stands for one.
> using Scalar = std::variant<double, ParamId>;
>
> enum class Kind : std::uint8_t {
>   Plane,
>   Sphere,
>   Box,
>   Cylinder,
>   Capsule,
>   Cone,
>   Torus,
>   Profile2D,
>   Revolve,
>   FaceSet,
>   Transform,
>   Scale,
>   Union,
>   Intersection,
>   Difference,
>   Complement,
>   Offset,
>   Sweep,
> };
> inline constexpr int kKindCount = 18;
> std::string_view kind_name(Kind);
>
> struct Node {
>   NodeId id;
>   Kind kind = Kind::Union;
>   std::string name;  // optional, for people
>   std::vector<NodeId> inputs;
>   std::vector<Scalar> args;
>   std::vector<ResourceId> resources;
>   // A suppressed node is treated as absent: a Boolean leaves it out. Nothing else can do without
>   // its input, so there it is an error (see validate).
>   bool suppressed = false;
>   friend bool operator==(const Node&, const Node&) = default;
> };
>
> struct Param {
>   ParamId id;
>   std::string name;
>   double value = 0.0;
>   friend bool operator==(const Param&, const Param&) = default;
> };
>
> class Graph {
>  public:
>   // Adds a node and returns its new id. Nothing is checked here: see validate.
>   NodeId add(Kind kind, std::span<const NodeId> inputs, std::span<const Scalar> args,
>              std::string_view name = {});
>   NodeId add(Kind kind, std::initializer_list<NodeId> inputs, std::initializer_list<Scalar> args,
>              std::string_view name = {});
>   // An imported solid. `exact` records what the importer found: every face is of a kind the kernel
>   // evaluates exactly and the shell is closed and consistent.
>   NodeId add_face_set(const ResourceId& solid, bool exact, std::string_view name = {});
>   // The solid that a tool sweeps along its moves (fieldgeom/sweep/sweep.h), named by its hash.
>   NodeId add_sweep(const ResourceId& swept, std::string_view name = {});
>   ParamId add_param(std::string_view name, double value);
>
>   // Edits. Each returns the edited graph; this one is unchanged. An id that does not exist gives
>   // back an equal graph.
>   Graph with_param(ParamId id, double value) const;
>   Graph with_node(const Node& node) const;  // replaces the node that has node.id
>   // Without the node, and without every mention of it as an input. Its id is not given out again.
>   Graph without_node(NodeId id) const;
>
>   // A graph from stored nodes and parameters, with the ids they were stored with
>   // (graph/shape.h). False, with `out` untouched, unless the ids are above 0 and increasing and
>   // the two next ids are above every id in use.
>   static bool restore(std::vector<Node> nodes, std::vector<Param> params, std::uint64_t next_node,
>                       std::uint64_t next_param, Graph& out);
>   // The ids the next node and the next parameter will get.
>   std::uint64_t next_node_id() const { return next_node_; }
>   std::uint64_t next_param_id() const { return next_param_; }
>
>   const Node* find(NodeId id) const;  // null when there is no such node
>   const Param* find_param(ParamId id) const;
>   std::span<const Node> nodes() const { return nodes_; }     // in id order
>   std::span<const Param> params() const { return params_; }  // in id order
>
>   // The number a scalar stands for now. NaN for a parameter that does not exist.
>   double value(const Scalar& s) const;
>   // The node's inputs without the suppressed ones.
>   std::vector<NodeId> active_inputs(const Node& node) const;
>
>   // What the field under `id` promises, by the rules of docs/ARCHITECTURE.md, section 3.2.
>   // Unknown on both sides for a node that validate rejects.
>   DistanceClass classify(NodeId id) const;
>   // Everything wrong with the graph under `root`. Empty when it can be compiled. Sizes of
>   // primitives and imported data are checked later, by compile, which knows them.
>   std::vector<Diagnostic> validate(NodeId root) const;
>   // What is wrong with each node taken by itself, also one that no shape uses: its kind, how many
>   // inputs and numbers it has, and the numbers. Empty when nothing is. The reader of a shape file
>   // asks this, so that a file is never half understood.
>   std::vector<Diagnostic> check_nodes() const;
>
>   friend bool operator==(const Graph&, const Graph&) = default;
>
>  private:
>   std::vector<Node> nodes_;
>   std::vector<Param> params_;
>   std::uint64_t next_node_ = 1;
>   std::uint64_t next_param_ = 1;
> };
>
> }  // namespace fg::graph
> ```
<!-- context:end -->

## Connections
- [[Array_15]] - `imports` [EXTRACTED]
- [[Graph]] - `contains` [EXTRACTED]
- [[Kind_4]] - `contains` [EXTRACTED]
- [[Node]] - `contains` [EXTRACTED]
- [[NodeId]] - `contains` [EXTRACTED]
- [[Param]] - `contains` [EXTRACTED]
- [[ParamId]] - `contains` [EXTRACTED]
- [[ResourceId]] - `contains` [EXTRACTED]
- [[Scalar]] - `contains` [EXTRACTED]
- [[benchmain.cpp]] - `imports` [EXTRACTED]
- [[compare]] - `imports` [EXTRACTED]
- [[cstdint]] - `imports` [EXTRACTED]
- [[curvature_test.cpp]] - `imports` [EXTRACTED]
- [[cut_support.h]] - `imports` [EXTRACTED]
- [[dfm_test.cpp]] - `imports` [EXTRACTED]
- [[diagnostic.h]] - `imports` [EXTRACTED]
- [[distance_class.h]] - `imports` [EXTRACTED]
- [[edit_test.cpp]] - `imports` [EXTRACTED]
- [[export_test.cpp]] - `imports` [EXTRACTED]
- [[face.cpp]] - `imports` [EXTRACTED]
- [[far_from_origin_test.cpp]] - `imports` [EXTRACTED]
- [[feature.h]] - `imports` [EXTRACTED]
- [[fgfingerprint.cpp]] - `imports` [EXTRACTED]
- [[field_apart_test.cpp]] - `imports` [EXTRACTED]
- [[graph.cpp]] - `imports` [EXTRACTED]
- [[graphfingerprint.h]] - `imports` [EXTRACTED]
- [[graph_test.cpp]] - `imports` [EXTRACTED]
- [[initializer_list_3]] - `imports` [EXTRACTED]
- [[patch_id_test.cpp]] - `imports` [EXTRACTED]
- [[program.h]] - `imports` [EXTRACTED]
- [[scan_test.cpp]] - `imports` [EXTRACTED]
- [[scene.h]] - `imports` [EXTRACTED]
- [[scene_support.h]] - `imports` [EXTRACTED]
- [[seam_free_test.cpp]] - `imports` [EXTRACTED]
- [[shape.h]] - `imports` [EXTRACTED]
- [[span_51]] - `imports` [EXTRACTED]
- [[stock.h]] - `imports` [EXTRACTED]
- [[string_148]] - `imports` [EXTRACTED]
- [[string_view_45]] - `imports` [EXTRACTED]
- [[variant]] - `imports` [EXTRACTED]
- [[vector_167]] - `imports` [EXTRACTED]
- [[view_slices.cpp]] - `imports` [EXTRACTED]
- [[view_test.cpp]] - `imports` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_185
---
source_file: "tests/graph_test.cpp"
type: "code"
community: "Expected Face Loops"
location: "L1"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Expected_Face_Loops
---

# graph_test.cpp

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

File [tests/graph_test.cpp](vscode://file/C:/Users/3agamawy/fieldgeom/tests/graph_test.cpp) · 276 lines

Recent commits:

- 2026-12-05 · `563f9c52` · graph: the field graph with distance classes and validation

Opening comment:

```cpp
// Tests for the field graph: it is a value, ids are never reused, the distance classes follow the
// table of docs/ARCHITECTURE.md section 3.2, and validate names everything that cannot be built.
```

> [!abstract]- Full source (276 lines)
> ```cpp
> // Tests for the field graph: it is a value, ids are never reused, the distance classes follow the
> // table of docs/ARCHITECTURE.md section 3.2, and validate names everything that cannot be built.
> #include <gtest/gtest.h>
>
> #include <algorithm>
> #include <cmath>
> #include <limits>
> #include <string>
> #include <vector>
>
> #include "fieldgeom/graph/graph.h"
>
> namespace {
>
> using fg::DistanceClass;
> using fg::DistanceKind;
> using fg::graph::Graph;
> using fg::graph::Kind;
> using fg::graph::Node;
> using fg::graph::NodeId;
> using fg::graph::ParamId;
> using fg::graph::ResourceId;
> using fg::graph::Scalar;
>
> constexpr DistanceKind E = DistanceKind::Exact;
> constexpr DistanceKind L = DistanceKind::LowerBound;
> constexpr DistanceKind U = DistanceKind::Unknown;
>
> NodeId box(Graph& g) { return g.add(Kind::Box, {}, {2.0, 3.0, 4.0}); }
> NodeId sphere(Graph& g) { return g.add(Kind::Sphere, {}, {5.0}); }
>
> // The outside and inside kinds of a node, as a pair.
> std::pair<DistanceKind, DistanceKind> sides(const Graph& g, NodeId id) {
>   const DistanceClass c = g.classify(id);
>   return {c.outside, c.inside};
> }
> std::pair<DistanceKind, DistanceKind> kinds(DistanceKind out, DistanceKind in) { return {out, in}; }
>
> std::vector<std::string> codes(const Graph& g, NodeId root) {
>   std::vector<std::string> out;
>   for (const fg::Diagnostic& d : g.validate(root)) {
>     EXPECT_EQ(d.severity, fg::Severity::Error);
>     EXPECT_FALSE(d.message.empty());
>     EXPECT_FALSE(d.effect.empty());
>     out.push_back(d.code);
>   }
>   return out;
> }
> bool has(const std::vector<std::string>& list, const std::string& code) {
>   return std::find(list.begin(), list.end(), code) != list.end();
> }
>
> TEST(Graph, IdsGoUpAndAreNeverReused) {
>   Graph g;
>   const NodeId a = box(g);
>   const NodeId b = sphere(g);
>   const NodeId u = g.add(Kind::Union, {a, b}, {}, "both");
>   EXPECT_LT(a, b);
>   EXPECT_LT(b, u);
>   ASSERT_NE(g.find(u), nullptr);
>   EXPECT_EQ(g.find(u)->name, "both");
>   EXPECT_EQ(g.find(u)->inputs, (std::vector<NodeId>{a, b}));
>   EXPECT_EQ(g.find(NodeId{99}), nullptr);
>   EXPECT_EQ(g.nodes().size(), 3U);
>   EXPECT_EQ(std::string(fg::graph::kind_name(Kind::Difference)), "difference");
> }
>
> TEST(Graph, AnEditGivesANewGraphAndLeavesTheOldOneAlone) {
>   Graph g;
>   const ParamId d = g.add_param("diameter", 10.0);
>   const NodeId hole = g.add(Kind::Cylinder, {}, {Scalar(d), Scalar(12.0)}, "hole");
>   const Graph before = g;
>
>   const Graph wider = g.with_param(d, 20.0);
>   EXPECT_EQ(g, before);
>   EXPECT_NE(wider, g);
>   EXPECT_EQ(g.value(g.find(hole)->args[0]), 10.0);
>   EXPECT_EQ(wider.value(wider.find(hole)->args[0]), 20.0);
>   EXPECT_EQ(wider.find_param(d)->name, "diameter");
>   EXPECT_EQ(wider.with_param(d, 10.0), before) << "undoing the edit gives the first graph back";
>
>   Node renamed = *g.find(hole);
>   renamed.name = "bore";
>   const Graph edited = g.with_node(renamed);
>   EXPECT_EQ(g.find(hole)->name, "hole");
>   EXPECT_EQ(edited.find(hole)->name, "bore");
>   EXPECT_EQ(edited.find(hole)->id, hole) << "the id survives the edit";
>
>   EXPECT_EQ(g.with_param(ParamId{77}, 1.0), g) << "an unknown id changes nothing";
>   EXPECT_TRUE(std::isnan(g.value(Scalar(ParamId{77}))));
> }
>
> TEST(Graph, PrimitivesAndExactImportedSolidsAreExactOnBothSides) {
>   Graph g;
>   for (const Kind k : {Kind::Plane, Kind::Sphere, Kind::Box, Kind::Cylinder, Kind::Capsule,
>                        Kind::Cone, Kind::Torus}) {
>     static const int kCount[] = {4, 1, 3, 2, 2, 3, 2};
>     const std::vector<Scalar> args(static_cast<std::size_t>(kCount[static_cast<int>(k)]), 1.0);
>     const NodeId id = g.add(k, std::span<const NodeId>(), args);
>     const DistanceClass c = g.classify(id);
>     EXPECT_EQ(c, (DistanceClass{E, E, 1.0, true})) << fg::graph::kind_name(k);
>   }
>   const NodeId solid = g.add_face_set(ResourceId{}, true);
>   EXPECT_EQ(g.classify(solid), (DistanceClass{E, E, 1.0, true}));
>   const NodeId partly = g.add_face_set(ResourceId{}, false);
>   EXPECT_EQ(g.classify(partly), (DistanceClass{L, L, 1.0, false}));
> }
>
> TEST(Graph, ClassesFollowTheTable) {
>   Graph g;
>   const NodeId a = box(g);
>   const NodeId b = sphere(g);
>   const NodeId c = g.add(Kind::Cylinder, {}, {1.0, 9.0});
>   const NodeId uni = g.add(Kind::Union, {a, b}, {});
>   const NodeId inter = g.add(Kind::Intersection, {a, b}, {});
>   const NodeId diff = g.add(Kind::Difference, {a, b}, {});
>
>   EXPECT_EQ(sides(g, uni), kinds(E, L));
>   EXPECT_EQ(sides(g, inter), kinds(L, E));
>   EXPECT_EQ(sides(g, diff), kinds(L, E));
>   EXPECT_EQ(sides(g, g.add(Kind::Complement, {a}, {})), kinds(E, E));
>   EXPECT_EQ(sides(g, g.add(Kind::Complement, {uni}, {})), kinds(L, E));
>   EXPECT_EQ(sides(g, g.add(Kind::Transform, {uni}, {1.0, 2.0, 3.0})), kinds(E, L));
>   EXPECT_EQ(sides(g, g.add(Kind::Scale, {inter}, {2.5})), kinds(L, E));
>
>   // Nesting: a side stays exact only while every step keeps it exact.
>   EXPECT_EQ(sides(g, g.add(Kind::Union, {uni, c}, {})), kinds(E, L));
>   EXPECT_EQ(sides(g, g.add(Kind::Union, {inter, c}, {})), kinds(L, L));
>   EXPECT_EQ(sides(g, g.add(Kind::Intersection, {uni, c}, {})), kinds(L, L));
>   EXPECT_EQ(sides(g, g.add(Kind::Intersection, {inter, c}, {})), kinds(L, E));
>   EXPECT_EQ(sides(g, g.add(Kind::Difference, {a, uni}, {})), kinds(L, E));
>   EXPECT_EQ(sides(g, g.add(Kind::Difference, {a, inter}, {})), kinds(L, L));
>   EXPECT_EQ(sides(g, g.add(Kind::Difference, {a, b, c}, {})), kinds(L, E));
>   EXPECT_EQ(sides(g, g.add(Kind::Difference, {uni, b}, {})), kinds(L, L));
>
>   // One input: the node changes nothing.
>   EXPECT_EQ(sides(g, g.add(Kind::Union, {inter}, {})), kinds(L, E));
>   EXPECT_EQ(sides(g, g.add(Kind::Intersection, {uni}, {})), kinds(E, L));
>
>   // Offsets: exact beyond the moved surface, a lower bound at best on the other side.
>   EXPECT_EQ(sides(g, g.add(Kind::Offset, {a}, {1.0})), kinds(E, L));
>   EXPECT_EQ(sides(g, g.add(Kind::Offset, {a}, {-0.5})), kinds(L, E));
>   EXPECT_EQ(sides(g, g.add(Kind::Offset, {a}, {0.0})), kinds(E, E));
>   EXPECT_EQ(sides(g, g.add(Kind::Offset, {uni}, {1.0})), kinds(E, L));
>   EXPECT_EQ(sides(g, g.add(Kind::Offset, {inter}, {-1.0})), kinds(L, E));
>
>   const DistanceClass all = g.classify(uni);
>   EXPECT_EQ(all.lipschitz, 1.0);
>   EXPECT_TRUE(all.complete);
> }
>
> TEST(Graph, AnOffsetOfASideThatIsOnlyABoundIsRejected) {
>   Graph g;
>   const NodeId a = box(g);
>   const NodeId b = sphere(g);
>   const NodeId uni = g.add(Kind::Union, {a, b}, {});
>   const NodeId inter = g.add(Kind::Intersection, {a, b}, {});
>
>   const NodeId shrunk_union = g.add(Kind::Offset, {uni}, {-1.0});
>   EXPECT_EQ(sides(g, shrunk_union), kinds(U, U));
>   EXPECT_EQ(codes(g, shrunk_union), (std::vector<std::string>{"graph.offset_of_bound"}));
>
>   const NodeId grown_inter = g.add(Kind::Offset, {inter}, {1.0});
>   EXPECT_EQ(sides(g, grown_inter), kinds(U, U));
>   EXPECT_EQ(codes(g, grown_inter), (std::vector<std::string>{"graph.offset_of_bound"}));
>
>   // The other direction, and no offset at all, are fine.
>   EXPECT_TRUE(codes(g, g.add(Kind::Offset, {uni}, {1.0})).empty());
>   EXPECT_TRUE(codes(g, g.add(Kind::Offset, {uni}, {0.0})).empty());
>
>   // What is built on a rejected node promises nothing either.
>   EXPECT_EQ(sides(g, g.add(Kind::Union, {shrunk_union, a}, {})), kinds(U, U));
> }
>
> TEST(Graph, AnImportedSolidWithFacesKnownOnlyByABoxIsIncomplete) {
>   Graph g;
>   const NodeId partly = g.add_face_set(ResourceId{}, false);
>   const NodeId a = box(g);
>   const NodeId both = g.add(Kind::Union, {partly, a}, {});
>   const DistanceClass c = g.classify(both);
>   EXPECT_EQ(c.outside, L);
>   EXPECT_EQ(c.inside, L);
>   EXPECT_FALSE(c.complete);
>   EXPECT_TRUE(codes(g, both).empty()) << "it can still be shown and probed";
>
>   // An offset needs the true shape.
>   const NodeId grown = g.add(Kind::Offset, {partly}, {1.0});
>   EXPECT_EQ(codes(g, grown), (std::vector<std::string>{"graph.incomplete_input"}));
> }
>
> TEST(Graph, SuppressedInputsOfABooleanAreLeftOut) {
>   Graph g;
>   const NodeId a = box(g);
>   const NodeId b = sphere(g);
>   const NodeId diff = g.add(Kind::Difference, {a, b}, {});
>   EXPECT_EQ(sides(g, diff), kinds(L, E));
>
>   Node off = *g.find(b);
>   off.suppressed = true;
>   const Graph without = g.with_node(off);
>   EXPECT_EQ(without.active_inputs(*without.find(diff)), (std::vector<NodeId>{a}));
>   EXPECT_EQ(sides(without, diff), kinds(E, E)) << "what is left is the box alone";
>   EXPECT_TRUE(codes(without, diff).empty());
>
>   // Nothing can do without the thing it starts from.
>   Node base_off = *g.find(a);
>   base_off.suppressed = true;
>   const Graph no_base = g.with_node(base_off);
>   EXPECT_EQ(codes(no_base, diff), (std::vector<std::string>{"graph.suppressed"}));
>   EXPECT_EQ(sides(no_base, diff), kinds(U, U));
>   EXPECT_EQ(codes(no_base, a), (std::vector<std::string>{"graph.suppressed"}));
>
>   Graph h;
>   const NodeId s = sphere(h);
>   const NodeId moved = h.add(Kind::Transform, {s}, {1.0, 0.0, 0.0});
>   Node s_off = *h.find(s);
>   s_off.suppressed = true;
>   EXPECT_EQ(codes(h.with_node(s_off), moved), (std::vector<std::string>{"graph.suppressed"}));
> }
>
> TEST(Graph, ValidateNamesWhatCannotBeBuilt) {
>   Graph g;
>   const NodeId a = box(g);
>   const NodeId b = sphere(g);
>   const NodeId good = g.add(Kind::Difference, {a, b}, {});
>   EXPECT_TRUE(codes(g, good).empty());
>   EXPECT_EQ(codes(g, NodeId{999}), (std::vector<std::string>{"graph.missing_node"}));
>
>   EXPECT_TRUE(has(codes(g, g.add(Kind::Union, {a, NodeId{999}}, {})), "graph.missing_node"));
>   EXPECT_TRUE(has(codes(g, g.add(Kind::Box, {}, {1.0, 2.0})), "graph.args"));
>   EXPECT_TRUE(has(codes(g, g.add(Kind::Sphere, {a}, {1.0})), "graph.inputs"));
>   EXPECT_TRUE(has(codes(g, g.add(Kind::Difference, {a}, {})), "graph.inputs"));
>   EXPECT_TRUE(has(codes(g, g.add(Kind::Union, {}, {})), "graph.inputs"));
>   EXPECT_TRUE(has(codes(g, g.add(Kind::Transform, {a}, {1.0, 2.0})), "graph.args"));
>   EXPECT_TRUE(codes(g, g.add(Kind::Transform, {a}, {1.0, 2.0, 3.0})).empty());
>   EXPECT_TRUE(has(codes(g, g.add(Kind::Scale, {a}, {0.0})), "graph.scale"));
>   EXPECT_TRUE(has(codes(g, g.add(Kind::Scale, {a}, {-2.0})), "graph.scale"));
>   EXPECT_TRUE(has(codes(g, g.add(Kind::Sphere, {}, {Scalar(ParamId{5})})), "graph.missing_param"));
>   const double inf = std::numeric_limits<double>::infinity();
>   EXPECT_TRUE(has(codes(g, g.add(Kind::Sphere, {}, {inf})), "graph.not_finite"));
>   EXPECT_TRUE(has(codes(g, g.add(Kind::Revolve, {a}, {})), "graph.unsupported"));
>   EXPECT_TRUE(has(codes(g, g.add(Kind::FaceSet, {}, {1.0})), "graph.resources"));
>
>   // A fault below the root is found too, and the message says which node it is about.
>   const NodeId bad = g.add(Kind::Box, {}, {1.0}, "plate");
>   const NodeId top = g.add(Kind::Union, {a, bad}, {});
>   const std::vector<fg::Diagnostic> found = g.validate(top);
>   ASSERT_EQ(found.size(), 1U);
>   EXPECT_EQ(found[0].entity_id, bad.v);
>   EXPECT_EQ(found[0].entity_type, "box");
>   EXPECT_NE(found[0].message.find("\"plate\""), std::string::npos);
>   EXPECT_EQ(sides(g, top), kinds(U, U));
> }
>
> TEST(Graph, ACycleIsFoundAndNotFollowedForever) {
>   Graph g;
>   const NodeId a = box(g);
>   const NodeId u = g.add(Kind::Union, {a}, {});
>   const NodeId v = g.add(Kind::Union, {u, a}, {});
>   Node loop = *g.find(u);
>   loop.inputs.push_back(v);  // u -> v -> u
>   const Graph cyclic = g.with_node(loop);
>   EXPECT_TRUE(has(codes(cyclic, v), "graph.cycle"));
>   EXPECT_EQ(sides(cyclic, v), kinds(U, U));
> }
>
> TEST(Graph, ASharedInputIsCheckedOnce) {
>   Graph g;
>   const NodeId bad = g.add(Kind::Box, {}, {1.0});
>   const NodeId left = g.add(Kind::Transform, {bad}, {1.0, 0.0, 0.0});
>   const NodeId right = g.add(Kind::Transform, {bad}, {-1.0, 0.0, 0.0});
>   const NodeId both = g.add(Kind::Union, {left, right}, {});
>   EXPECT_EQ(codes(g, both), (std::vector<std::string>{"graph.args"}));
> }
>
> }  // namespace
> ```
<!-- context:end -->

## Connections
- [[TEST()_23]] - `contains` [EXTRACTED]
- [[algorithm]] - `imports` [EXTRACTED]
- [[box()_2]] - `contains` [EXTRACTED]
- [[cmath]] - `imports` [EXTRACTED]
- [[codes()_1]] - `contains` [EXTRACTED]
- [[graph.h]] - `imports` [EXTRACTED]
- [[gtest]] - `imports` [EXTRACTED]
- [[has()]] - `contains` [EXTRACTED]
- [[kinds()_1]] - `contains` [EXTRACTED]
- [[limits]] - `imports` [EXTRACTED]
- [[sides()]] - `contains` [EXTRACTED]
- [[sphere()]] - `contains` [EXTRACTED]
- [[string_64]] - `imports` [EXTRACTED]
- [[vector_66]] - `imports` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Expected_Face_Loops
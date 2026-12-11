---
source_file: "tests/field_apart_test.cpp"
type: "code"
community: "Community 294"
location: "L1"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_294
---

# field_apart_test.cpp

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

File [tests/field_apart_test.cpp](vscode://file/C:/Users/3agamawy/fieldgeom/tests/field_apart_test.cpp) · 247 lines

Recent commits:

- 2026-12-11 · `1777200ea` · Phase 1 up to Gate 1: steps 1 to 7, shapes in Python, viewer sizes, five planned steps

Opening comment:

```cpp
// Sign convention: NEGATIVE inside (union = min). Units: millimetres.
//
// docs/specs/STEPS_1_TO_7.md, step #6 (marks 89 and 90): the field is geometry alone. An answer
// holds a distance, its bound, a direction, a status and the record of the face it belongs to.
// The record says where an answer came from, and later which operation of a process made that
// surface. Nothing reads it back: no number of an answer depends on it.
//
// Process data (a tool, a feed, a spindle speed) and motion along a path (velocity, acceleration,
// jerk) live above the field, in modules that the modules of the field may not include. That is
// mark 88, checked by tools/check_layering.cmake.
```

> [!abstract]- Full source (247 lines)
> ```cpp
> // Sign convention: NEGATIVE inside (union = min). Units: millimetres.
> //
> // docs/specs/STEPS_1_TO_7.md, step #6 (marks 89 and 90): the field is geometry alone. An answer
> // holds a distance, its bound, a direction, a status and the record of the face it belongs to.
> // The record says where an answer came from, and later which operation of a process made that
> // surface. Nothing reads it back: no number of an answer depends on it.
> //
> // Process data (a tool, a feed, a spindle speed) and motion along a path (velocity, acceleration,
> // jerk) live above the field, in modules that the modules of the field may not include. That is
> // mark 88, checked by tools/check_layering.cmake.
> #include <gtest/gtest.h>
>
> #include <cstring>
> #include <fstream>
> #include <iostream>
> #include <iterator>
> #include <map>
> #include <memory>
> #include <random>
> #include <string>
> #include <type_traits>
> #include <vector>
>
> #include "fieldgeom/api/engine.h"
> #include "fieldgeom/api/scene.h"
> #include "fieldgeom/compile/program.h"
> #include "fieldgeom/core/patch_id.h"
> #include "fieldgeom/eval/evaluator.h"
> #include "fieldgeom/graph/graph.h"
> #include "fieldgeom/graph/shape.h"
> #include "fieldgeom/io/source.h"
>
> namespace {
>
> using fg::Vec3;
> using fg::eval::Sample;
> using fg::graph::Graph;
> using fg::graph::Node;
> using fg::graph::NodeId;
> using fg::graph::ParamId;
> using fg::graph::Scalar;
> using ScenePtr = std::shared_ptr<const fg::api::Scene>;
>
> struct Design {
>   Graph g;
>   NodeId root;
>   std::map<std::uint64_t, std::uint64_t> was;  // the id a node had in the file, by its id here
> };
>
> Design read(const std::string& name) {
>   std::ifstream in(std::string(FG_TEST_DATA_DIR) + "/shape/" + name + ".shape.json",
>                    std::ios::binary);
>   const std::string text(std::istreambuf_iterator<char>(in), {});
>   fg::graph::Shape shape;
>   fg::Diagnostics found;
>   EXPECT_TRUE(fg::graph::from_json(text, shape, found)) << name;
>   Design d{shape.graph, shape.root, {}};
>   for (const Node& n : d.g.nodes()) d.was[n.id.v] = n.id.v;
>   return d;
> }
>
> // The same design with other ids. `spare` nodes and one parameter that nothing uses come first,
> // so every id is larger. `turned`: the nodes are also made in another order, the last input of
> // each first, so a node that had the smaller id of two can have the larger one.
> Design renumbered(const Design& from, int spare, bool turned) {
>   Design d;
>   d.g.add_param("not used", 1.0);
>   for (int i = 0; i < spare; ++i) d.g.add(fg::graph::Kind::Sphere, {}, {1.0 + i});
>   std::map<std::uint64_t, ParamId> param;
>   for (const fg::graph::Param& p : from.g.params()) param[p.id.v] = d.g.add_param(p.name, p.value);
>   std::map<std::uint64_t, NodeId> made;
>   const auto make = [&](const auto& self, NodeId id) -> NodeId {
>     if (const auto at = made.find(id.v); at != made.end()) return at->second;
>     const Node& n = *from.g.find(id);
>     std::vector<NodeId> inputs(n.inputs.size());
>     for (std::size_t k = 0; k < inputs.size(); ++k) {
>       const std::size_t i = turned ? inputs.size() - 1 - k : k;
>       inputs[i] = self(self, n.inputs[i]);
>     }
>     std::vector<Scalar> args = n.args;
>     for (Scalar& s : args) {
>       if (const ParamId* p = std::get_if<ParamId>(&s)) s = param.at(p->v);
>     }
>     Node node = n;
>     node.id = d.g.add(n.kind, inputs, args, n.name);
>     node.inputs = inputs;
>     node.args = args;
>     d.g = d.g.with_node(node);  // with what add() does not take: suppressed
>     d.was[node.id.v] = from.was.at(id.v);
>     return made[id.v] = node.id;
>   };
>   d.root = make(make, from.root);
>   return d;
> }
>
> bool same_bits(double a, double b) { return std::memcmp(&a, &b, sizeof a) == 0; }
> // Every number of the two answers, bit for bit, and the status.
> bool same_numbers(const Sample& a, const Sample& b) {
>   return same_bits(a.value, b.value) && same_bits(a.error_bound, b.error_bound) &&
>          same_bits(a.gradient.x, b.gradient.x) && same_bits(a.gradient.y, b.gradient.y) &&
>          same_bits(a.gradient.z, b.gradient.z) && a.status == b.status;
> }
>
> struct Engines {
>   std::shared_ptr<fg::api::Engine> plain = fg::api::Engine::create();
>   std::shared_ptr<fg::api::Engine> card;
>   Engines() {
>     fg::api::EngineConfig with;
>     with.threads = 4;
>     with.gpu = true;
>     card = fg::api::Engine::create(with);
>   }
> };
> ScenePtr loaded(fg::api::Engine& engine, const std::string& name, const Design& d) {
>   fg::graph::Shape shape;
>   shape.graph = d.g;
>   shape.root = d.root;
>   const auto job = engine.load(
>       std::make_unique<fg::io::MemorySource>(name + ".shape.json", fg::graph::to_json(shape)));
>   return job->wait() == fg::api::JobState::Succeeded ? job->scene() : nullptr;
> }
>
> const char* const kDesigns[] = {"block_with_hole", "demo_block",        "milled_part",
>                                 "rounded_pocket",  "one_of_everything", "rc_chassis"};
>
> }  // namespace
>
> // Mark 90. Five members: with a sixth, the line that takes them apart does not compile.
> TEST(FieldApart, AnAnswerHoldsGeometryAndItsRecordAndNothingElse) {
>   Sample s;
>   s.value = -2.5;
>   const auto& [value, bound, gradient, record, status] = s;
>   static_assert(std::is_same_v<decltype(s.value), double>, "the distance, in mm");
>   static_assert(std::is_same_v<decltype(s.error_bound), double>, "how far off it can be, in mm");
>   static_assert(std::is_same_v<decltype(s.gradient), fg::Vec3>, "the direction away from it");
>   static_assert(std::is_same_v<decltype(s.patch), fg::PatchId>, "the record of its face");
>   static_assert(std::is_same_v<decltype(s.status), fg::eval::Status>, "what the bound means");
>   static_assert(sizeof(fg::PatchId) == 8, "one 64-bit record");
>   static_assert(sizeof(Sample) == 5 * 8 + 2 * 8, "two numbers, three more, a record, a status");
>   EXPECT_EQ(value, -2.5);
>   EXPECT_EQ(bound, 0.0);
>   EXPECT_EQ(gradient.x, 0.0);
>   EXPECT_EQ(record, fg::PatchId{});
>   EXPECT_EQ(status, fg::eval::Status::Unknown);
> }
>
> // Mark 89, the reference.
> TEST(FieldApart, NoNumberOfAnAnswerDependsOnTheIdsOfTheNodes) {
>   std::size_t points = 0;
>   std::size_t other_numbers = 0;
>   std::size_t other_face = 0;
>   std::size_t other_record = 0;
>   std::size_t kept_its_id = 0;  // the named node has, by chance, the id it had before
>   for (const char* name : kDesigns) {
>     const Design file = read(name);
>     const auto first = fg::compile::compile(file.g, file.root).program;
>     ASSERT_NE(first, nullptr) << name;
>     const fg::Box3 box = first->bounds;
>     for (const bool turned : {false, true}) {
>       const Design other = renumbered(file, 7, turned);
>       const auto second = fg::compile::compile(other.g, other.root).program;
>       ASSERT_NE(second, nullptr) << name;
>       std::mt19937_64 rng(0x5eed'0006);
>       const auto unit = [&rng] { return static_cast<double>(rng() >> 11) * 0x1.0p-53; };
>       for (int i = 0; i < 2000; ++i) {
>         const Vec3 size = box.hi - box.lo;
>         const Vec3 p = box.lo + Vec3{(1.4 * unit() - 0.2) * size.x, (1.4 * unit() - 0.2) * size.y,
>                                      (1.4 * unit() - 0.2) * size.z};
>         const Sample a = fg::eval::evaluate(*first, p).sample;
>         const Sample b = fg::eval::evaluate(*second, p).sample;
>         ++points;
>         other_numbers += same_numbers(a, b) ? 0 : 1;
>         // The record names the same face of the same node, under the node's other id.
>         const auto was = other.was.find(b.patch.node());
>         const bool same_face = a.patch.role() == b.patch.role() &&
>                                a.patch.face() == b.patch.face() &&
>                                a.patch.instance() == b.patch.instance() && was != other.was.end() &&
>                                was->second == a.patch.node();
>         other_face += same_face ? 0 : 1;
>         other_record += a.patch == b.patch ? 0 : 1;
>         kept_its_id += a.patch.node() == b.patch.node() ? 1 : 0;
>       }
>     }
>   }
>   EXPECT_EQ(other_numbers, 0U);
>   EXPECT_EQ(other_face, 0U);
>   // The ids did change: a test in which they stayed would prove nothing. The record is another
>   // one wherever the named node has another id, and a few nodes get their old id back by chance.
>   EXPECT_EQ(other_record + kept_its_id, points);
>   EXPECT_GT(other_record, points / 2);
>   std::cout << "[ measured ] " << points << " points of " << std::size(kDesigns)
>             << " designs with other node ids: " << other_numbers
>             << " with another value, bound, direction or status, " << other_face
>             << " with another face, " << other_record << " with another record, " << kept_its_id
>             << " whose node kept its id by chance\n";
> }
>
> // Mark 89, the GPU.
> TEST(FieldApart, NoNumberOfAGpuAnswerDependsOnTheIdsOfTheNodes) {
>   Engines e;
>   std::string no_gpu;
>   fg::eval::EvalOptions quick;
>   quick.within_mm = 1e-3;
>   std::size_t points = 0;
>   std::size_t other_numbers = 0;
>   std::size_t left = 0;
>   for (const char* name : kDesigns) {
>     const Design file = read(name);
>     const ScenePtr first = loaded(*e.plain, name, file);
>     ASSERT_NE(first, nullptr) << name;
>     const fg::Box3 box = first->program->bounds;
>     std::mt19937_64 rng(0x5eed'0006);
>     const auto unit = [&rng] { return static_cast<double>(rng() >> 11) * 0x1.0p-53; };
>     std::vector<Vec3> at(2000);
>     for (Vec3& p : at) {
>       const Vec3 size = box.hi - box.lo;
>       p = box.lo + Vec3{(1.4 * unit() - 0.2) * size.x, (1.4 * unit() - 0.2) * size.y,
>                         (1.4 * unit() - 0.2) * size.z};
>     }
>     const auto a = e.card->evaluate(first, at, quick);
>     ASSERT_EQ(a->wait(), fg::api::JobState::Succeeded) << name;
>     for (const bool turned : {false, true}) {
>       const ScenePtr second = loaded(*e.plain, name, renumbered(file, 7, turned));
>       ASSERT_NE(second, nullptr) << name;
>       const auto b = e.card->evaluate(second, at, quick);
>       ASSERT_EQ(b->wait(), fg::api::JobState::Succeeded) << name;
>       ASSERT_EQ(a->samples().size(), at.size()) << name;
>       ASSERT_EQ(b->samples().size(), at.size()) << name;
>       if (!a->gpu().used || !b->gpu().used) {
>         no_gpu = b->gpu().why;
>         continue;
>       }
>       EXPECT_EQ(a->gpu().left, b->gpu().left) << name;
>       left += b->gpu().left;
>       for (std::size_t i = 0; i < at.size(); ++i) {
>         other_numbers += same_numbers(a->samples()[i], b->samples()[i]) ? 0 : 1;
>         ++points;
>       }
>     }
>   }
>   if (!no_gpu.empty()) GTEST_SKIP() << no_gpu;
>   EXPECT_EQ(other_numbers, 0U);
>   std::cout << "[ measured ] " << points
>             << " points on the GPU with other node ids: " << other_numbers
>             << " with another value, bound, direction or status; " << left
>             << " left to the processor\n";
> }
> ```
<!-- context:end -->

## Connections
- [[Design]] - `contains` [EXTRACTED]
- [[Engines_1]] - `contains` [EXTRACTED]
- [[Memory_5]] - `imports` [EXTRACTED]
- [[ScenePtr]] - `contains` [EXTRACTED]
- [[TEST()_1]] - `contains` [EXTRACTED]
- [[cstring]] - `imports` [EXTRACTED]
- [[engine.h]] - `imports` [EXTRACTED]
- [[evaluator.h]] - `imports` [EXTRACTED]
- [[fstream]] - `imports` [EXTRACTED]
- [[graph.h]] - `imports` [EXTRACTED]
- [[gtest]] - `imports` [EXTRACTED]
- [[iostream]] - `imports` [EXTRACTED]
- [[iterator]] - `imports` [EXTRACTED]
- [[loaded()]] - `contains` [EXTRACTED]
- [[map_16]] - `imports` [EXTRACTED]
- [[patch_id.h]] - `imports` [EXTRACTED]
- [[program.h]] - `imports` [EXTRACTED]
- [[random]] - `imports` [EXTRACTED]
- [[read()]] - `contains` [EXTRACTED]
- [[renumbered()]] - `contains` [EXTRACTED]
- [[same_bits()]] - `contains` [EXTRACTED]
- [[same_numbers()]] - `contains` [EXTRACTED]
- [[scene.h]] - `imports` [EXTRACTED]
- [[shape.h]] - `imports` [EXTRACTED]
- [[source.h]] - `imports` [EXTRACTED]
- [[string_122]] - `imports` [EXTRACTED]
- [[type_traits]] - `imports` [EXTRACTED]
- [[vector_129]] - `imports` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_294
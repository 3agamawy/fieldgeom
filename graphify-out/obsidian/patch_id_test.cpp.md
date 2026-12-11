---
source_file: "tests/patch_id_test.cpp"
type: "code"
community: "Community 294"
location: "L1"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_294
---

# patch_id_test.cpp

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

File [tests/patch_id_test.cpp](vscode://file/C:/Users/3agamawy/fieldgeom/tests/patch_id_test.cpp) · 275 lines

Recent commits:

- 2026-12-11 · `1777200ea` · Phase 1 up to Gate 1: steps 1 to 7, shapes in Python, viewer sizes, five planned steps

Opening comment:

```cpp
// The provenance record (docs/specs/STEPS_1_TO_7.md, step #1, marks 60 to 63 and 65).
//
// THE NUMBERS IN THIS FILE ARE A BINARY INTERFACE. A test that fails here means that saved
// selections, the service's payloads and the Python results would no longer mean what they meant.
// Do not change a number here to make a test pass.
```

> [!abstract]- Full source (275 lines)
> ```cpp
> // The provenance record (docs/specs/STEPS_1_TO_7.md, step #1, marks 60 to 63 and 65).
> //
> // THE NUMBERS IN THIS FILE ARE A BINARY INTERFACE. A test that fails here means that saved
> // selections, the service's payloads and the Python results would no longer mean what they meant.
> // Do not change a number here to make a test pass.
> #include <gtest/gtest.h>
>
> #include <cstdint>
> #include <random>
> #include <string>
> #include <vector>
>
> #include "fieldgeom/api/scene.h"
> #include "fieldgeom/compile/program.h"
> #include "fieldgeom/core/json.h"
> #include "fieldgeom/core/json_value.h"
> #include "fieldgeom/core/patch_id.h"
> #include "fieldgeom/eval/evaluator.h"
> #include "fieldgeom/graph/graph.h"
> #include "fieldgeom/graph/shape.h"
>
> namespace {
>
> using fg::PatchId;
> using fg::SurfaceRole;
>
> struct Pinned {
>   SurfaceRole role;
>   std::uint8_t value;
>   const char* name;
> };
> // Every role there is, with the value it keeps for ever.
> const Pinned kRoles[] = {
>     {SurfaceRole::None, 0, "none"},
>     {SurfaceRole::ImportedFace, 1, "imported_face"},
>     {SurfaceRole::PrimitiveFace, 2, "primitive_face"},
>     {SurfaceRole::FeatureFace, 3, "feature_face"},
>     {SurfaceRole::SweptCut, 16, "swept_cut"},
>     {SurfaceRole::CuttingFlute, 17, "cutting_flute"},
>     {SurfaceRole::NonCenterCore, 18, "non_center_core"},
>     {SurfaceRole::NeckRelief, 19, "neck_relief"},
>     {SurfaceRole::Shank, 20, "shank"},
>     {SurfaceRole::HolderTaper, 21, "holder_taper"},
>     {SurfaceRole::Blend, 32, "blend"},
> };
>
> // Mark 60.
> TEST(PatchId, TheLayoutIsPinned) {
>   static_assert(sizeof(PatchId) == 8);
>   static_assert(alignof(PatchId) == 8);
>   static_assert(sizeof(fg::eval::PatchId) == 8, "the evaluator's record is this one");
>   EXPECT_EQ(PatchId::kRoleBits, 8);
>   EXPECT_EQ(PatchId::kOpBits, 20);
>   EXPECT_EQ(PatchId::kParentBits, 18);
>   EXPECT_EQ(PatchId::kMaxOp, 1'048'575U);
>   EXPECT_EQ(PatchId::kMaxParent, 262'143U);
>   EXPECT_EQ(PatchId::kNoFace, 262'143U);
>
>   // Each field alone, at its largest value: where it sits in the 64 bits.
>   EXPECT_EQ(PatchId(static_cast<SurfaceRole>(255), 0, 0, 0).bits, 0xFF00'0000'0000'0000ULL);
>   EXPECT_EQ(PatchId(SurfaceRole::None, PatchId::kMaxOp, 0, 0).bits, 0x00FF'FFF0'0000'0000ULL);
>   EXPECT_EQ(PatchId(SurfaceRole::None, 0, PatchId::kMaxParent, 0).bits, 0x0000'000F'FFFC'0000ULL);
>   EXPECT_EQ(PatchId(SurfaceRole::None, 0, 0, PatchId::kMaxParent).bits, 0x0000'0000'0003'FFFFULL);
>   // One record, written out by hand: role 1, node 7, face 5, placement 3.
>   const PatchId one(SurfaceRole::ImportedFace, 7, 5, 3);
>   EXPECT_EQ(one.bits, (1ULL << 56) | (7ULL << 36) | (5ULL << 18) | 3ULL);
>   EXPECT_EQ(fg::to_text(one), "0100007000140003");
>
>   EXPECT_TRUE(PatchId().none());
>   EXPECT_EQ(PatchId().bits, 0U);
>   EXPECT_EQ(PatchId().role(), SurfaceRole::None);
> }
>
> TEST(PatchId, EveryRoleKeepsItsValueAndItsName) {
>   int roles = 0;
>   for (int value = 0; value < 256; ++value) {
>     const Pinned* pinned = nullptr;
>     for (const Pinned& p : kRoles) {
>       if (p.value == value) pinned = &p;
>     }
>     const bool is = fg::is_role(static_cast<std::uint8_t>(value));
>     EXPECT_EQ(is, pinned != nullptr) << value;
>     if (pinned != nullptr) {
>       ++roles;
>       EXPECT_EQ(static_cast<int>(pinned->role), value);
>       EXPECT_STREQ(fg::role_name(pinned->role), pinned->name);
>     }
>   }
>   EXPECT_EQ(roles, 11);
> }
>
> // Mark 61.
> TEST(PatchId, PackingAndUnpackingGiveTheTupleBack) {
>   const auto check = [](SurfaceRole role, std::uint64_t op, std::uint64_t a, std::uint64_t b) {
>     ASSERT_TRUE(PatchId::fits(op, a, b));
>     const PatchId p(role, op, a, b);
>     EXPECT_EQ(p.role(), role);
>     EXPECT_EQ(p.op_id(), op);
>     EXPECT_EQ(p.parent_a(), a);
>     EXPECT_EQ(p.parent_b(), b);
>     EXPECT_EQ(p.node(), op);
>     EXPECT_EQ(p.face(), a);
>     EXPECT_EQ(p.instance(), b);
>     const std::string text = fg::to_text(p);
>     EXPECT_EQ(text.size(), 16U);
>     const auto back = fg::patch_from_text(text);
>     ASSERT_TRUE(back.has_value()) << text;
>     EXPECT_EQ(back->bits, p.bits);
>     EXPECT_EQ(PatchId::from_bits(p.bits), p);
>   };
>   for (const Pinned& r : kRoles) {
>     for (const std::uint64_t op : {std::uint64_t{0}, std::uint64_t{1}, PatchId::kMaxOp}) {
>       for (const std::uint64_t a : {std::uint64_t{0}, std::uint64_t{1}, PatchId::kMaxParent}) {
>         for (const std::uint64_t b : {std::uint64_t{0}, std::uint64_t{1}, PatchId::kMaxParent}) {
>           check(r.role, op, a, b);
>         }
>       }
>     }
>   }
>   std::mt19937_64 rng(20261210);
>   for (int i = 0; i < 100'000; ++i) {
>     const Pinned& r = kRoles[rng() % std::size(kRoles)];
>     check(r.role, rng() & PatchId::kMaxOp, rng() & PatchId::kMaxParent,
>           rng() & PatchId::kMaxParent);
>   }
> }
>
> TEST(PatchId, WhatDoesNotFitIsRefusedAndNeverCutShort) {
>   EXPECT_TRUE(PatchId::fits(PatchId::kMaxOp, PatchId::kMaxParent, PatchId::kMaxParent));
>   EXPECT_FALSE(PatchId::fits(PatchId::kMaxOp + 1, 0, 0));
>   EXPECT_FALSE(PatchId::fits(0, PatchId::kMaxParent + 1, 0));
>   EXPECT_FALSE(PatchId::fits(0, 0, PatchId::kMaxParent + 1));
>   EXPECT_FALSE(PatchId::fits(~std::uint64_t{0}, 0, 0));
>
>   // The text form: 16 lower-case hexadecimal digits and a role that exists.
>   EXPECT_FALSE(fg::patch_from_text("").has_value());
>   EXPECT_FALSE(fg::patch_from_text("0100007000140003 ").has_value());
>   EXPECT_FALSE(fg::patch_from_text("010000700014000").has_value());
>   EXPECT_FALSE(fg::patch_from_text("0100007000140003a").has_value());
>   EXPECT_FALSE(fg::patch_from_text("0100007000I40003").has_value());
>   EXPECT_FALSE(fg::patch_from_text("0100007000A40003").has_value()) << "upper case";
>   EXPECT_FALSE(fg::patch_from_text("0400007000140003").has_value()) << "role 4 is not a role";
>   EXPECT_FALSE(fg::patch_from_text("ff00007000140003").has_value());
>   EXPECT_TRUE(fg::patch_from_text("0000000000000000").has_value()) << "no surface";
> }
>
> TEST(PatchId, RecordsSortByRoleThenOperationThenParents) {
>   const PatchId a(SurfaceRole::ImportedFace, 9, 9, 9);
>   const PatchId b(SurfaceRole::PrimitiveFace, 0, 0, 0);
>   EXPECT_LT(a, b);
>   EXPECT_LT(PatchId(SurfaceRole::ImportedFace, 1, 9, 9),
>             PatchId(SurfaceRole::ImportedFace, 2, 0, 0));
>   EXPECT_LT(PatchId(SurfaceRole::ImportedFace, 1, 1, 9),
>             PatchId(SurfaceRole::ImportedFace, 1, 2, 0));
>   EXPECT_LT(PatchId(SurfaceRole::ImportedFace, 1, 1, 1),
>             PatchId(SurfaceRole::ImportedFace, 1, 1, 2));
> }
>
> // Mark 62, second half: a record of every role through the JSON that the command line and the
> // service write, and back.
> TEST(PatchId, EveryRoleGoesThroughJsonAndComesBackWithTheSameBits) {
>   std::mt19937_64 rng(62);
>   for (const Pinned& r : kRoles) {
>     for (int i = 0; i < 200; ++i) {
>       const PatchId p = r.role == SurfaceRole::None
>                             ? PatchId()
>                             : PatchId(r.role, rng() & PatchId::kMaxOp, rng() & PatchId::kMaxParent,
>                                       rng() & PatchId::kMaxParent);
>       fg::JsonWriter w;
>       fg::api::patch_json(p, w);
>       const std::string text = w.take();
>       fg::JsonValue value;
>       fg::JsonError error;
>       ASSERT_TRUE(fg::parse_json(text, value, error)) << text << ": " << error.message;
>       const auto back = fg::api::patch_from_json(value);
>       ASSERT_TRUE(back.has_value()) << text;
>       EXPECT_EQ(back->bits, p.bits) << text;
>       // The numbers beside the id are for people and for scripts. They must be the id's own.
>       ASSERT_NE(value.get("role"), nullptr);
>       EXPECT_EQ(value.get("role")->text, r.name);
>       EXPECT_EQ(value.get("op_id")->count, p.op_id());
>       EXPECT_EQ(value.get("parent_a")->count, p.parent_a());
>       EXPECT_EQ(value.get("parent_b")->count, p.parent_b());
>     }
>   }
> }
>
> TEST(PatchId, JsonWhoseNumbersDoNotAgreeWithItsIdIsRefused) {
>   const auto read = [](const std::string& text) {
>     fg::JsonValue value;
>     fg::JsonError error;
>     EXPECT_TRUE(fg::parse_json(text, value, error)) << text;
>     return fg::api::patch_from_json(value);
>   };
>   const std::string good =
>       R"({"id": "0100007000140003", "role": "imported_face", "op_id": 7, "parent_a": 5, "parent_b": 3})";
>   ASSERT_TRUE(read(good).has_value());
>   EXPECT_EQ(read(good)->bits, 0x0100007000140003ULL);
>   EXPECT_TRUE(read(R"({"id": "0100007000140003"})").has_value()) << "the id alone is enough";
>   EXPECT_FALSE(read(R"({"id": "0100007000140003", "op_id": 8})").has_value());
>   EXPECT_FALSE(read(R"({"id": "0100007000140003", "role": "blend"})").has_value());
>   EXPECT_FALSE(read(R"({"id": "0100007000140003", "parent_a": 6})").has_value());
>   EXPECT_FALSE(read(R"({"id": "0100007000140003", "parent_b": 4})").has_value());
>   EXPECT_FALSE(read(R"({"op_id": 7, "parent_a": 5, "parent_b": 3})").has_value()) << "no id";
>   EXPECT_FALSE(read(R"({"id": 72057594037927936})").has_value()) << "an id is text";
>   EXPECT_FALSE(read(R"("0100007000140003")").has_value()) << "an object is expected";
> }
>
> // What an answer says: the role by the kind of leaf, and the three numbers as before step #1.
> TEST(PatchId, AnAnswerNamesTheRoleOfItsLeaf) {
>   fg::graph::Graph g;
>   const auto ball = g.add(fg::graph::Kind::Sphere, {}, {10.0}, "ball");
>   const fg::compile::Compiled c = fg::compile::compile(g, ball);
>   ASSERT_NE(c.program, nullptr);
>   const fg::eval::Sample s = fg::eval::evaluate(*c.program, {20.0, 0.0, 0.0}).sample;
>   EXPECT_EQ(s.patch.role(), SurfaceRole::PrimitiveFace);
>   EXPECT_EQ(s.patch.op_id(), ball.v);
>   EXPECT_EQ(s.patch.parent_a(), 0U);
>   EXPECT_EQ(s.patch.parent_b(), 0U) << "placed nowhere";
>   EXPECT_EQ(s.patch, fg::compile::patch_of(c.program->leaves[0], 0));
> }
>
> std::vector<fg::Diagnostic> compile_text(const std::string& text) {
>   fg::graph::Shape shape;
>   fg::Diagnostics found;
>   EXPECT_TRUE(fg::graph::from_json(text, shape, found)) << text;
>   return fg::compile::compile(shape.graph, shape.root).diagnostics;
> }
> bool has(const std::vector<fg::Diagnostic>& found, const std::string& code) {
>   for (const fg::Diagnostic& d : found) {
>     if (d.code == code) return true;
>   }
>   return false;
> }
>
> // Mark 63.
> TEST(PatchId, ANodeIdThatTheRecordCannotHoldIsRefused) {
>   const auto shape = [](std::uint64_t id) {
>     return R"({"fieldgeom_shape": 1, "units": "mm", "root": )" + std::to_string(id) +
>            R"(, "params": [], "nodes": [{"id": )" + std::to_string(id) +
>            R"(, "kind": "sphere", "args": [10]}]})";
>   };
>   EXPECT_TRUE(compile_text(shape(1'048'575)).empty()) << "the largest id that fits";
>   const auto found = compile_text(shape(1'048'576));
>   EXPECT_TRUE(has(found, "identity.limit"));
>   for (const fg::Diagnostic& d : found) {
>     EXPECT_EQ(d.severity, fg::Severity::Error);
>     EXPECT_NE(d.message.find("1048576"), std::string::npos) << d.message;
>     EXPECT_NE(d.message.find("1048575"), std::string::npos) << d.message;
>   }
>   EXPECT_TRUE(has(compile_text(shape(18'000'000'000'000'000'000ULL)), "identity.limit"));
> }
>
> TEST(PatchId, MorePlacementsThanTheRecordCanHoldAreRefused) {
>   // Entry 0 of the placements is "placed nowhere", so 262,143 placed copies are the most.
>   const auto copies = [](std::uint32_t count) {
>     fg::graph::Graph g;
>     const auto ball = g.add(fg::graph::Kind::Sphere, {}, {1.0});
>     std::vector<fg::graph::NodeId> placed;
>     placed.reserve(count);
>     for (std::uint32_t i = 0; i < count; ++i) {
>       placed.push_back(g.add(fg::graph::Kind::Transform, {ball}, {3.0 * i, 0.0, 0.0}));
>     }
>     const auto all = g.add(fg::graph::Kind::Union, placed, {});
>     return fg::compile::compile(g, all);
>   };
>   const fg::compile::Compiled fits = copies(262'143);
>   EXPECT_NE(fits.program, nullptr);
>   EXPECT_TRUE(fits.diagnostics.empty());
>   const fg::compile::Compiled over = copies(262'144);
>   EXPECT_EQ(over.program, nullptr);
>   EXPECT_TRUE(has(over.diagnostics, "identity.limit"));
> }
>
> }  // namespace
> ```
<!-- context:end -->

## Connections
- [[Pinned]] - `contains` [EXTRACTED]
- [[TEST()_18]] - `contains` [EXTRACTED]
- [[compile_text()]] - `contains` [EXTRACTED]
- [[cstdint]] - `imports` [EXTRACTED]
- [[evaluator.h]] - `imports` [EXTRACTED]
- [[graph.h]] - `imports` [EXTRACTED]
- [[gtest]] - `imports` [EXTRACTED]
- [[has()_2]] - `contains` [EXTRACTED]
- [[json.h]] - `imports` [EXTRACTED]
- [[json_value.h]] - `imports` [EXTRACTED]
- [[patch_id.h]] - `imports` [EXTRACTED]
- [[program.h]] - `imports` [EXTRACTED]
- [[random]] - `imports` [EXTRACTED]
- [[scene.h]] - `imports` [EXTRACTED]
- [[shape.h]] - `imports` [EXTRACTED]
- [[string_122]] - `imports` [EXTRACTED]
- [[vector_129]] - `imports` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_294
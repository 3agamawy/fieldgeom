---
source_file: "tests/feature_test.cpp"
type: "code"
community: "Community 225"
location: "L1"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_225
---

# feature_test.cpp

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

File [tests/feature_test.cpp](vscode://file/C:/Users/3agamawy/fieldgeom/tests/feature_test.cpp) · 794 lines

Recent commits:

- 2026-12-11 · `1777200ea` · Phase 1 up to Gate 1: steps 1 to 7, shapes in Python, viewer sizes, five planned steps
- 2026-12-05 · `b303582da` · feature layer: features over the graph, edits as commands, a state for every feature

Opening comment:

```cpp
// The feature layer (P2 criteria 25 to 28, docs/specs/P2.md, sections 9 and 10): records over the
// graph that say what a piece of geometry is, edits as commands with undo, a state for every
// feature after every edit, names that never move by a guess, and every surface accounted for.
```

> [!abstract]- Full source (794 lines)
> ```cpp
> // The feature layer (P2 criteria 25 to 28, docs/specs/P2.md, sections 9 and 10): records over the
> // graph that say what a piece of geometry is, edits as commands with undo, a state for every
> // feature after every edit, names that never move by a guess, and every surface accounted for.
> #include <gtest/gtest.h>
>
> #include <algorithm>
> #include <cmath>
> #include <cstdlib>
> #include <cstring>
> #include <filesystem>
> #include <fstream>
> #include <iostream>
> #include <numbers>
> #include <random>
> #include <set>
> #include <sstream>
> #include <string>
> #include <vector>
>
> #include "fieldgeom/api/engine.h"
> #include "fieldgeom/compile/program.h"
> #include "fieldgeom/feature/check.h"
> #include "fieldgeom/graph/feature.h"
> #include "fieldgeom/graph/history.h"
> #include "fieldgeom/graph/shape.h"
> #include "fieldgeom/query/query.h"
>
> namespace {
>
> using fg::feature::State;
> using fg::graph::Command;
> using fg::graph::Datum;
> using fg::graph::FaceOrigin;
> using fg::graph::FaceRef;
> using fg::graph::Feature;
> using fg::graph::FeatureId;
> using fg::graph::Found;
> using fg::graph::History;
> using fg::graph::Kind;
> using fg::graph::Node;
> using fg::graph::NodeId;
> using fg::graph::ParamId;
> using fg::graph::Scalar;
> using fg::graph::Shape;
>
> // Applies the commands, which must be accepted.
> void must(Shape& shape, std::vector<Command> commands) {
>   fg::Diagnostics found;
>   ASSERT_TRUE(fg::graph::apply(shape, commands, found))
>       << (found.items().empty() ? "" : found.items()[0].message);
> }
>
> // The block of criterion 25: 40 x 30 x 12 about the origin, minus a hole 10 across along z, with
> // its two features and one datum. Nodes 1 to 3, parameter 1, features 1 (the block) and 2 (the
> // hole).
> const NodeId kBlock{1};
> const NodeId kDrill{2};
> const ParamId kDiameter{1};
> const FeatureId kBase{1};
> const FeatureId kHole{2};
>
> Shape block_with_hole() {
>   Shape s;
>   fg::graph::Graph& g = s.graph;
>   const ParamId d = g.add_param("hole_diameter", 10.0);
>   const NodeId block = g.add(Kind::Box, {}, {40.0, 30.0, 12.0}, "block");
>   const NodeId drill = g.add(Kind::Cylinder, {}, {Scalar(d), 20.0}, "drill");
>   s.root = g.add(Kind::Difference, {block, drill}, {}, "block with hole");
>
>   Feature base;
>   base.name = "block";
>   base.kind = "base";
>   base.makers = {block};
>   base.faces = {{"top", 1, {block, 5}}, {"bottom", 1, {block, 4}}};
>   Feature hole;
>   hole.name = "H1";
>   hole.kind = "hole";
>   hole.makers = {drill};
>   // The tool is longer than the block is thick: it passes beyond both faces, and its two ends
>   // are openings.
>   hole.faces = {{"wall", 1, {drill, 0}}, {"entry", 1, {drill, 2}}, {"exit", 1, {drill, 1}}};
>   hole.inputs = {FaceRef{kBase, "top", 1}};
>   hole.relations = {{fg::graph::RelationKind::DependsOn, kBase}};
>   hole.note = "clearance hole for a pin";
>   Datum axis;
>   axis.name = "hole axis";
>   axis.kind = fg::graph::DatumKind::Axis;
>   axis.args = {0.0, 0.0, 0.0, 0.0, 0.0, 1.0};
>   must(s, {fg::graph::DeclareFeature{base}, fg::graph::DeclareFeature{hole},
>            fg::graph::AddDatum{axis}});
>   return s;
> }
>
> std::shared_ptr<const fg::compile::Program> compiled(const Shape& s) {
>   const fg::compile::Compiled c = fg::compile::compile(s.graph, s.root);
>   EXPECT_NE(c.program, nullptr) << (c.diagnostics.empty() ? "" : c.diagnostics[0].message);
>   return c.program;
> }
>
> const fg::feature::Status& status_of(const std::vector<fg::feature::Status>& all, FeatureId id) {
>   for (const fg::feature::Status& s : all) {
>     if (s.feature == id) {
>       return s;
>     }
>   }
>   ADD_FAILURE() << "no status for feature " << id.v;
>   return all.front();
> }
>
> std::string text_of(const fg::feature::Status& s) {
>   return std::string(fg::feature::state_name(s.state)) + ": " + s.what + " [" + s.where + "] " +
>          s.remedy;
> }
>
> std::string stored(const std::string& name) {
>   std::ifstream in(std::filesystem::path(FG_TEST_DATA_DIR) / "shape" / name, std::ios::binary);
>   std::ostringstream all;
>   all << in.rdbuf();
>   return all.str();
> }
>
> bool same_bits(const fg::eval::Sample& a, const fg::eval::Sample& b) {
>   return std::memcmp(&a.value, &b.value, sizeof a.value) == 0 &&
>          std::memcmp(&a.error_bound, &b.error_bound, sizeof a.error_bound) == 0 &&
>          std::memcmp(&a.gradient, &b.gradient, sizeof a.gradient) == 0 && a.patch == b.patch &&
>          a.status == b.status;
> }
>
> // ------------------------------------------------------------------------------ the catalogue
> TEST(Features, TheCatalogueHasEveryStandardKindOnce) {
>   std::set<std::string_view> kinds;
>   for (const fg::graph::KindRule& k : fg::graph::catalogue()) {
>     EXPECT_TRUE(kinds.insert(k.kind).second) << k.kind;
>     EXPECT_FALSE(k.meaning.empty()) << k.kind;
>     std::set<std::string_view> roles;
>     for (const fg::graph::RoleRule& r : k.roles) {
>       EXPECT_TRUE(roles.insert(r.role).second) << k.kind << " " << r.role;
>       EXPECT_FALSE(r.meaning.empty()) << k.kind << " " << r.role;
>     }
>     EXPECT_EQ(fg::graph::kind_rule(k.kind), &k);
>   }
>   // What docs/specs/P2.md, section 9, lists.
>   for (const char* kind : {"hole",
>                            "counterbored_hole",
>                            "countersunk_hole",
>                            "tapped_hole",
>                            "pocket",
>                            "slot",
>                            "step",
>                            "boss",
>                            "rib",
>                            "web",
>                            "dome",
>                            "chamfer",
>                            "fillet",
>                            "blend",
>                            "linear_pattern",
>                            "circular_pattern",
>                            "mirror",
>                            "shell",
>                            "draft",
>                            "shoulder",
>                            "groove",
>                            "thread",
>                            "engraving",
>                            "embossing",
>                            "dogbone",
>                            "base",
>                            "other"}) {
>     EXPECT_TRUE(kinds.contains(kind)) << kind;
>   }
>   EXPECT_EQ(fg::graph::kind_rule("gear"), nullptr);
>   EXPECT_EQ(fg::graph::expect_of("hole", "wall"), fg::graph::Expect::Ring);
>   EXPECT_EQ(fg::graph::expect_of("hole", "exit"), fg::graph::Expect::None);
>   EXPECT_EQ(fg::graph::expect_of("hole", "a role of my own"), fg::graph::Expect::Some);
>   std::cout << "[ features ] the catalogue has " << kinds.size() << " kinds\n";
> }
>
> // ---------------------------------------------------------------------------- the shape file
> TEST(Features, SavedLoadedAndSavedAgainIsTheSameBytesAndTheStoredFileIsTheOneBuiltInCode) {
>   const Shape built = block_with_hole();
>   const std::string first = fg::graph::to_json(built);
>   Shape loaded;
>   fg::Diagnostics found;
>   ASSERT_TRUE(fg::graph::from_json(first, loaded, found))
>       << (found.items().empty() ? first : found.items()[0].message);
>   EXPECT_EQ(loaded, built);
>   EXPECT_EQ(fg::graph::to_json(loaded), first);
>   EXPECT_NE(first.find("\"features\": ["), std::string::npos);
>   EXPECT_NE(first.find("{\"role\": \"wall\", \"node\": 2, \"face\": 0}"), std::string::npos)
>       << first;
>
> #ifdef _MSC_VER
> #pragma warning(push)
> #pragma warning(disable : 4996)  // getenv: read before any thread exists
> #endif
>   const char* const update = std::getenv("FG_UPDATE_SHAPES");
> #ifdef _MSC_VER
> #pragma warning(pop)
> #endif
>   const char* const name = "block_with_hole_feature.shape.json";
>   if (update != nullptr && std::string(update) == "1") {
>     std::ofstream(std::filesystem::path(FG_TEST_DATA_DIR) / "shape" / name, std::ios::binary)
>         << first;
>   }
>   EXPECT_EQ(stored(name), first);
>
>   // Ids that were given out and are gone are not given out again after a load.
>   Shape edited = built;
>   must(edited, {fg::graph::RemoveFeature{kHole}, fg::graph::RemoveDatum{fg::graph::DatumId{1}}});
>   const std::string after = fg::graph::to_json(edited);
>   EXPECT_NE(after.find("\"next_ids\": [4, 2, 3, 2]"), std::string::npos) << after;
>   Shape again;
>   ASSERT_TRUE(fg::graph::from_json(after, again, found));
>   EXPECT_EQ(again, edited);
>   Feature another;
>   another.kind = "other";
>   must(again, {fg::graph::DeclareFeature{another}});
>   EXPECT_EQ(again.features.list.back().id, FeatureId{3});
> }
>
> TEST(Features, RecordsThatAreNotInOrderAreRefusedWithTheirReason) {
>   const std::string good = fg::graph::to_json(block_with_hole());
>   struct Case {
>     const char* from;
>     const char* to;
>     const char* code;
>   };
>   const Case cases[] = {
>       {"\"kind\": \"hole\"", "\"kind\": \"gear\"", "feature.kind"},
>       {"\"role\": \"entry\"", "\"role\": \"wall\"", "feature.face_name"},
>       {"{\"kind\": \"depends_on\", \"to\": 1}", "{\"kind\": \"depends_on\", \"to\": 9}",
>        "feature.reference"},
>       {"{\"kind\": \"depends_on\", \"to\": 1}", "{\"kind\": \"likes\", \"to\": 1}", "shape.kind"},
>       {"\"makers\": [2]", "\"makers\": [2], \"colour\": \"red\"", "shape.unknown_member"},
>       {"\"makers\": [2]", "\"makers\": [0]", "shape.value"},
>       {"\"face\": 0}", "\"face\": -1}", "shape.value"},
>       {"{\"id\": 2, \"kind\": \"hole\"", "{\"id\": 1, \"kind\": \"hole\"", "shape.ids"},
>       {"\"args\": [0, 0, 0, 0, 0, 1]", "\"args\": [0, 0, 0, 0, 0]", "datum.args"},
>       {"\"args\": [0, 0, 0, 0, 0, 1]", "\"args\": [0, 0, 0, 0, 0, 0]", "datum.args"},
>       {"\"args\": [0, 0, 0, 0, 0, 1]", "\"args\": [0, 0, 0, 0, 0, {\"param\": 7}]", "datum.args"},
>       {"\"kind\": \"axis\"", "\"kind\": \"line\"", "shape.kind"},
>   };
>   for (const Case& c : cases) {
>     std::string text = good;
>     const std::size_t at = text.find(c.from);
>     ASSERT_NE(at, std::string::npos) << c.from << "\n" << good;
>     text.replace(at, std::strlen(c.from), c.to);
>     Shape out = block_with_hole();
>     const Shape before = out;
>     fg::Diagnostics found;
>     EXPECT_FALSE(fg::graph::from_json(text, out, found)) << c.to;
>     EXPECT_EQ(found.count(c.code), 1U)
>         << c.to << ": " << (found.items().empty() ? "nothing" : found.items()[0].code);
>     EXPECT_EQ(out, before) << "nothing of a refused file is used";
>   }
> }
>
> // ----------------------------------------------------------------------- commands and history
> TEST(History, ARefusedCommandChangesNothingAndSaysWhy) {
>   const Shape first = block_with_hole();
>   Node lonely;
>   lonely.kind = Kind::Difference;
>   lonely.inputs = {kBlock};
>   Feature unknown;
>   unknown.kind = "gear";
>   const std::vector<std::vector<Command>> refused = {
>       {fg::graph::SetParam{ParamId{9}, 1.0}},
>       {fg::graph::SetParam{kDiameter, std::nan("")}},
>       {fg::graph::SetParam{kDiameter, -3.0}},  // the graph takes it, and a cylinder cannot be built
>       {fg::graph::SetSuppressed{NodeId{9}, true}},
>       {fg::graph::SetSuppressed{kBlock,
>                                 true}},    // a difference cannot do without what it starts from
>       {fg::graph::RemoveNode{NodeId{3}}},  // the root
>       {fg::graph::RemoveNode{kDrill}},     // would leave the difference with one input
>       {fg::graph::SetRoot{NodeId{9}}},
>       {fg::graph::SetNode{Node{NodeId{3}, Kind::Difference, "", {kBlock}, {}, {}, false}}},
>       {fg::graph::DeclareFeature{unknown}},
>       {fg::graph::RemoveFeature{FeatureId{9}}},
>       // The second of two commands is refused: the first is not kept either.
>       {fg::graph::SetParam{kDiameter, 12.0}, fg::graph::RemoveDatum{fg::graph::DatumId{5}}},
>   };
>   (void)lonely;
>   History history(first);
>   std::size_t n = 0;
>   for (const std::vector<Command>& commands : refused) {
>     fg::Diagnostics found;
>     const bool accepted = history.apply(commands, "edit", found);
>     // A size the kernel cannot build is found by compile, not by the graph: that one is accepted.
>     if (n == 2) {
>       EXPECT_TRUE(accepted);
>       EXPECT_TRUE(history.undo());
>     } else {
>       EXPECT_FALSE(accepted) << n;
>       EXPECT_TRUE(found.has_errors()) << n;
>       EXPECT_FALSE(found.items()[0].message.empty());
>     }
>     EXPECT_EQ(history.head(), first) << n;
>     ++n;
>   }
> }
>
> TEST(History, UndoAndRedoGiveEveryRevisionBackByteForByte) {
>   History history(block_with_hole());
>   std::vector<std::string> bytes{fg::graph::to_json(history.head())};
>   fg::Diagnostics found;
>   ASSERT_TRUE(history.apply(fg::graph::SetParam{kDiameter, 20.0}, found));
>   bytes.push_back(fg::graph::to_json(history.head()));
>   Node pin;
>   pin.kind = Kind::Capsule;
>   pin.name = "pin";
>   pin.args = {2.0, 5.0};
>   const Command add[] = {fg::graph::AddNode{pin}};
>   ASSERT_TRUE(history.apply(add, "add a pin", found));
>   bytes.push_back(fg::graph::to_json(history.head()));
>   ASSERT_TRUE(history.apply(fg::graph::RemoveNode{NodeId{4}}, found));
>   bytes.push_back(fg::graph::to_json(history.head()));
>   EXPECT_EQ(history.size(), 4U);
>   EXPECT_EQ(history.label(2), "add a pin");
>   EXPECT_NE(bytes[3], bytes[1]) << "the id of the pin is not given out again, and the file says so";
>   EXPECT_NE(bytes[3].find("\"next_ids\": [5, 2]"), std::string::npos) << bytes[3];
>
>   for (std::size_t at = 3; at-- > 0;) {
>     ASSERT_TRUE(history.undo());
>     EXPECT_EQ(fg::graph::to_json(history.head()), bytes[at]) << at;
>   }
>   EXPECT_FALSE(history.undo());
>   for (std::size_t at = 1; at < 4; ++at) {
>     ASSERT_TRUE(history.redo());
>     EXPECT_EQ(fg::graph::to_json(history.head()), bytes[at]) << at;
>   }
>   EXPECT_FALSE(history.redo());
>
>   // An edit after an undo goes on from there: what was undone is dropped.
>   ASSERT_TRUE(history.undo());
>   ASSERT_TRUE(history.undo());
>   ASSERT_TRUE(history.apply(fg::graph::SetParam{kDiameter, 8.0}, found));
>   EXPECT_EQ(history.size(), 3U);
>   EXPECT_FALSE(history.redo());
> }
>
> // ------------------------------------------------------------------- criterion 25: the hole test
> TEST(FeatureLayer, TheHoleSurvivesAnEditAndUndoGivesTheFirstVersionBack) {
>   History history(block_with_hole());
>   const Shape first = history.head();
>   const std::string first_bytes = fg::graph::to_json(first);
>   const auto before = compiled(first);
>   ASSERT_NE(before, nullptr);
>
>   // What is true of the hole at a given radius: the wall is the surface there, the answer leads
>   // to the feature and its face name, and on the axis the distance is the radius.
>   const auto hole_is = [](const Shape& s, const fg::compile::Program& program, double radius) {
>     double largest = 0.0;
>     for (int k = 0; k < 72; ++k) {
>       const double angle = 2.0 * std::numbers::pi * k / 72.0;
>       for (const double z : {-5.5, -2.0, 0.0, 3.25, 5.5}) {
>         // The four points on the axes are exactly on the wall. The others are within the
>         // rounding of a sine and a cosine of it, which is below 2e-15 mm at this size.
>         const bool exact = k % 18 == 0;
>         const fg::Vec3 p = exact ? fg::Vec3{k == 0    ? radius
>                                             : k == 36 ? -radius
>                                                       : 0.0,
>                                             k == 18   ? radius
>                                             : k == 54 ? -radius
>                                                       : 0.0,
>                                             z}
>                                  : fg::Vec3{radius * std::cos(angle), radius * std::sin(angle), z};
>         const fg::eval::Sample at = fg::query::probe(program, p);
>         EXPECT_EQ(at.status, fg::eval::Status::Certified);
>         EXPECT_LE(std::abs(at.value), at.error_bound + (exact ? 0.0 : 2e-15))
>             << "radius " << radius << ", sample " << k << ", z " << z;
>         largest = std::max(largest, std::abs(at.value));
>         EXPECT_EQ(at.patch.node(), kDrill.v);
>         const fg::graph::Owner owner =
>             fg::graph::owner_of(s.features, s.graph, {NodeId{at.patch.node()}, at.patch.face()});
>         EXPECT_EQ(owner.feature, kHole);
>         EXPECT_EQ(owner.role, "wall");
>       }
>     }
>     const fg::eval::Sample axis = fg::query::probe(program, {0.0, 0.0, 0.0});
>     EXPECT_EQ(axis.value, radius);
>     EXPECT_EQ(axis.status, fg::eval::Status::Certified);
>     return largest;
>   };
>   const double off_before = hole_is(first, *before, 5.0);
>   std::vector<fg::feature::Status> states = fg::feature::check(first, before.get());
>   EXPECT_EQ(status_of(states, kHole).state, State::Ok) << text_of(status_of(states, kHole));
>   EXPECT_EQ(status_of(states, kBase).state, State::Ok) << text_of(status_of(states, kBase));
>
>   // The edit: the diameter from 10 to 20, as a command.
>   fg::Diagnostics found;
>   ASSERT_TRUE(history.apply(fg::graph::SetParam{kDiameter, 20.0}, found));
>   const Shape second = history.head();
>   const auto after = compiled(second);
>   ASSERT_NE(after, nullptr);
>   const double off_after = hole_is(second, *after, 10.0);
>   EXPECT_EQ(second.features, first.features) << "the feature and its face names are unchanged";
>   states = fg::feature::check(second, after.get());
>   EXPECT_EQ(status_of(states, kHole).state, State::Ok) << text_of(status_of(states, kHole));
>   const fg::feature::FaceCheck& wall = status_of(states, kHole).faces[0];
>   EXPECT_EQ(wall.name.role, "wall");
>   EXPECT_EQ(wall.sectors, 72U);
>   EXPECT_EQ(wall.sectors_shown, 72U);
>   // The old wall is no surface any more: a point on it is 5 from the new one.
>   const fg::eval::Sample old_wall = fg::query::probe(*after, {5.0, 0.0, 0.0});
>   EXPECT_NEAR(old_wall.value, 5.0, old_wall.error_bound);
>   EXPECT_LT(old_wall.error_bound, 1e-13);
>
>   // Far from the hole nothing changed, in any bit. "Far" is decided here from the sizes alone,
>   // not from the answers: the nearest point of the part is on a face of the block in both
>   // versions. Outside the block that is where the nearest point of the block is not in the
>   // wider hole, and inside it where a face of the block is nearer than the wider hole's wall.
>   const double wide = 10.0;    // the radius after the edit
>   const double margin = 1e-6;  // keeps ties out of both groups
>   std::mt19937_64 rng(0x5eed'2c19);
>   const auto unit = [&rng] { return static_cast<double>(rng() >> 11) * 0x1.0p-53; };
>   int far = 0;
>   int near = 0;
>   int differ = 0;
>   for (int i = 0; i < 20000; ++i) {
>     const double x = -30.0 + 60.0 * unit();
>     const double y = -25.0 + 50.0 * unit();
>     const double z = -12.0 + 24.0 * unit();
>     const bool inside = std::abs(x) < 20.0 && std::abs(y) < 15.0 && std::abs(z) < 6.0;
>     bool is_far = false;
>     if (inside) {
>       const double to_face = std::min({20.0 - std::abs(x), 15.0 - std::abs(y), 6.0 - std::abs(z)});
>       is_far = std::hypot(x, y) - wide > to_face + margin;
>     } else {
>       is_far = std::hypot(std::clamp(x, -20.0, 20.0), std::clamp(y, -15.0, 15.0)) > wide + margin;
>     }
>     if (!is_far) {
>       ++near;
>       continue;
>     }
>     const fg::eval::Sample a = fg::query::probe(*before, {x, y, z});
>     const fg::eval::Sample b = fg::query::probe(*after, {x, y, z});
>     ++far;
>     EXPECT_EQ(a.patch.node(), kBlock.v) << x << " " << y << " " << z;
>     if (!same_bits(a, b) && ++differ <= 3) {
>       ADD_FAILURE() << "at " << x << " " << y << " " << z << ": " << a.value << " +- "
>                     << a.error_bound << " (" << fg::eval::to_string(a.status) << ") became "
>                     << b.value << " +- " << b.error_bound << " (" << fg::eval::to_string(b.status)
>                     << ")";
>     }
>   }
>   EXPECT_GT(far, 5000);
>   EXPECT_GT(near, 1000);
>   EXPECT_EQ(differ, 0);
>
>   // Undo gives the first version back, byte for byte, and redo the second.
>   const std::string second_bytes = fg::graph::to_json(second);
>   EXPECT_NE(second_bytes, first_bytes);
>   ASSERT_TRUE(history.undo());
>   EXPECT_EQ(fg::graph::to_json(history.head()), first_bytes);
>   EXPECT_EQ(history.head(), first);
>   ASSERT_TRUE(history.redo());
>   EXPECT_EQ(fg::graph::to_json(history.head()), second_bytes);
>
>   std::cout << "[ features ] the hole test: on the wall the value is at most " << off_before
>             << " mm at radius 5 and " << off_after << " mm at radius 10; " << far
>             << " of 20000 points are far from the hole and " << differ
>             << " of them differ in any bit; wall: " << wall.samples << " samples, " << wall.shown
>             << " on the part, " << wall.bound_only << " of those answered bound-only\n";
> }
>
> // --------------------------------------------------- criterion 26: the hole that is too wide
> TEST(FeatureLayer, AHoleThatBreaksOutOfTheBlockIsNeverCalledOk) {
>   // The block is 30 wide. From 30 on the hole cuts through its long sides, and from 50 on
>   // (the diagonal of 40 x 30) nothing of the block is left.
>   for (const double diameter : {30.5, 31.0, 35.0, 39.0, 45.0, 60.0}) {
>     History history(block_with_hole());
>     fg::Diagnostics found;
>     ASSERT_TRUE(history.apply(fg::graph::SetParam{kDiameter, diameter}, found));
>     const auto program = compiled(history.head());
>     ASSERT_NE(program, nullptr);
>     const std::vector<fg::feature::Status> states =
>         fg::feature::check(history.head(), program.get());
>     const fg::feature::Status& hole = status_of(states, kHole);
>     EXPECT_EQ(hole.state, diameter < 50.0 ? State::Changed : State::Broken)
>         << diameter << ": " << text_of(hole);
>     EXPECT_NE(hole.state, State::Ok);
>     // The reason says what failed, on which entity and what to do.
>     EXPECT_NE(hole.what.find("\"wall\""), std::string::npos) << hole.what;
>     EXPECT_NE(hole.where.find("cylinder #2 \"drill\""), std::string::npos) << hole.where;
>     EXPECT_FALSE(hole.remedy.empty());
>     if (diameter == 35.0) {
>       EXPECT_NE(hole.what.find("no longer goes all the way round"), std::string::npos);
>       std::cout << "[ features ] the 35 mm hole: " << text_of(hole) << "\n";
>     }
>   }
>   // A drill too short to go through: its two ends are no openings any more.
>   History history(block_with_hole());
>   fg::Diagnostics found;
>   Node drill = *history.head().graph.find(kDrill);
>   drill.args[1] = 6.0;
>   ASSERT_TRUE(history.apply(fg::graph::SetNode{drill}, found));
>   const auto program = compiled(history.head());
>   const std::vector<fg::feature::Status> states = fg::feature::check(history.head(), program.get());
>   EXPECT_EQ(status_of(states, kHole).state, State::Changed) << text_of(status_of(states, kHole));
>   EXPECT_NE(status_of(states, kHole).what.find("is an opening, and it is closed"),
>             std::string::npos)
>       << status_of(states, kHole).what;
>
>   // The limit of looking with samples, measured and not asserted: a hole that breaks out by
>   // less than a sector is wide may be called ok.
>   for (const double diameter : {30.01, 30.05, 30.2}) {
>     History narrow(block_with_hole());
>     ASSERT_TRUE(narrow.apply(fg::graph::SetParam{kDiameter, diameter}, found));
>     const auto cut = compiled(narrow.head());
>     const fg::feature::Status hole = status_of(fg::feature::check(narrow.head(), cut.get()), kHole);
>     std::cout << "[ features ] a hole of " << diameter << " mm in the 30 mm block is called "
>               << fg::feature::state_name(hole.state) << "\n";
>   }
> }
>
> // -------------------------------------------------------- criterion 27: names and status
> // A plate with two holes and a note that refers to three faces by name. The second hole is
> // feature 3: its tool is node 4, moved to its place by node 5.
> const FeatureId kSecondHole{3};
>
> Shape plate_with_two_holes() {
>   Shape s = block_with_hole();
>   Node tool;
>   tool.kind = Kind::Cylinder;
>   tool.name = "drill 2";
>   tool.args = {6.0, 20.0};
>   Node moved;
>   moved.kind = Kind::Transform;
>   moved.name = "second hole";
>   moved.inputs = {NodeId{4}};
>   moved.args = {12.0, 0.0, 0.0};
>   Node part = *s.graph.find(NodeId{3});
>   part.inputs.push_back(NodeId{5});
>   Feature hole;
>   hole.name = "H2";
>   hole.kind = "hole";
>   hole.makers = {NodeId{5}};
>   hole.faces = {
>       {"wall", 1, {NodeId{4}, 0}}, {"entry", 1, {NodeId{4}, 2}}, {"exit", 1, {NodeId{4}, 1}}};
>   Feature note;
>   note.name = "pitch";
>   note.kind = "other";
>   note.note = "the two holes are 12 apart";
>   note.inputs = {FaceRef{kHole, "wall", 1}, FaceRef{kSecondHole, "wall", 1},
>                  FaceRef{kBase, "top", 1}};
>   must(s, {fg::graph::AddNode{tool}, fg::graph::AddNode{moved}, fg::graph::SetNode{part},
>            fg::graph::DeclareFeature{hole}, fg::graph::DeclareFeature{note}});
>   return s;
> }
>
> TEST(FeatureLayer, AReferenceIsFoundByItsNameOrReportedNeverGuessed) {
>   History history(plate_with_two_holes());
>   fg::Diagnostics found;
>   std::uint64_t resolved = 0;
>   fg::graph::ReferenceCount total;
>   // Every reference the model holds, after every step, counted by how it was resolved.
>   const auto count = [&](const Shape& s) {
>     const fg::graph::ReferenceCount c = fg::graph::count_references(s.features, s.graph);
>     total.by_name += c.by_name;
>     total.waiting += c.waiting;
>     total.missing += c.missing;
>     total.not_found += c.not_found;
>     resolved += c.total();
>     return c;
>   };
>   const auto state = [&](FeatureId id) {
>     const auto program = compiled(history.head());
>     return status_of(fg::feature::check(history.head(), program.get()), id);
>   };
>   const FaceRef wall2{kSecondHole, "wall", 1};
>   const auto how = [&](const FaceRef& r) {
>     return fg::graph::resolve(history.head().features, history.head().graph, r);
>   };
>
>   fg::graph::ReferenceCount c = count(history.head());
>   EXPECT_EQ(c.by_name, 4U);  // the three of the note and the one of H1
>   EXPECT_EQ(c.total(), 4U);
>   EXPECT_EQ(state(kSecondHole).state, State::Ok) << text_of(state(kSecondHole));
>   EXPECT_EQ(how(wall2).how, Found::ByName);
>   ASSERT_EQ(how(wall2).faces.size(), 1U);
>   EXPECT_EQ(how(wall2).faces[0], (FaceOrigin{NodeId{4}, 0}));
>
>   // Suppress the maker: the feature waits, and so does the reference to its wall.
>   ASSERT_TRUE(history.apply(fg::graph::SetSuppressed{NodeId{5}, true}, found));
>   EXPECT_EQ(state(kSecondHole).state, State::Waiting) << text_of(state(kSecondHole));
>   EXPECT_EQ(state(kHole).state, State::Ok);
>   EXPECT_EQ(how(wall2).how, Found::Waiting);
>   c = count(history.head());
>   EXPECT_EQ(c.by_name, 3U);
>   EXPECT_EQ(c.waiting, 1U);
>   ASSERT_TRUE(history.undo());
>
>   // Delete it: the feature is missing, and the reference says so. It does not move to the
>   // other hole, which is the nearest thing left.
>   const Command gone[] = {fg::graph::RemoveNode{NodeId{5}}, fg::graph::RemoveNode{NodeId{4}}};
>   ASSERT_TRUE(history.apply(gone, "delete the second hole", found));
>   EXPECT_EQ(state(kSecondHole).state, State::Missing) << text_of(state(kSecondHole));
>   EXPECT_EQ(how(wall2).how, Found::Missing);
>   EXPECT_TRUE(how(wall2).faces.empty());
>   c = count(history.head());
>   EXPECT_EQ(c.by_name, 3U);
>   EXPECT_EQ(c.missing, 1U);
>   ASSERT_TRUE(history.undo());
>
>   // A name that does not exist is not found, whatever else there is.
>   EXPECT_EQ(how({kSecondHole, "floor", 1}).how, Found::NotFound);
>   EXPECT_EQ(how({kSecondHole, "wall", 2}).how, Found::NotFound);
>   EXPECT_EQ(how({FeatureId{77}, "wall", 1}).how, Found::NotFound);
>
>   // Rebuild the plain hole H1 as a counterbored one, as one step: a new drill, a wider and
>   // shallower one from above, and the feature's names moved to the new nodes.
>   Node bore;
>   bore.kind = Kind::Cylinder;
>   bore.name = "bore";
>   bore.args = {Scalar(kDiameter), 20.0};
>   Node wide;
>   wide.kind = Kind::Cylinder;
>   wide.name = "counterbore";
>   wide.args = {18.0, 6.0};
>   Node lifted;  // from z = 3 to z = 9: three into the block, three beyond its top
>   lifted.kind = Kind::Transform;
>   lifted.inputs = {NodeId{7}};
>   lifted.args = {0.0, 0.0, 6.0};
>   Node tool;
>   tool.kind = Kind::Union;
>   tool.name = "counterbored tool";
>   tool.inputs = {NodeId{6}, NodeId{8}};
>   Node part = *history.head().graph.find(NodeId{3});
>   part.inputs = {kBlock, NodeId{9}, NodeId{5}};
>   Feature rebuilt = *history.head().features.find(kHole);
>   rebuilt.kind = "counterbored_hole";
>   rebuilt.makers = {NodeId{9}};
>   rebuilt.faces = {{"wall", 1, {NodeId{6}, 0}},
>                    {"counterbore_wall", 1, {NodeId{7}, 0}},
>                    {"seat", 1, {NodeId{7}, 1}},
>                    {"entry", 1, {NodeId{7}, 2}},
>                    {"exit", 1, {NodeId{6}, 1}}};
>   const Command rebuild[] = {fg::graph::AddNode{bore},      fg::graph::AddNode{wide},
>                              fg::graph::AddNode{lifted},    fg::graph::AddNode{tool},
>                              fg::graph::SetNode{part},      fg::graph::RemoveNode{kDrill},
>                              fg::graph::SetFeature{rebuilt}};
>   ASSERT_TRUE(history.apply(rebuild, "counterbore H1", found))
>       << (found.items().empty() ? "" : found.items()[0].message);
>   const FaceRef wall1{kHole, "wall", 1};
>   EXPECT_EQ(how(wall1).how, Found::ByName) << "\"wall\" still resolves";
>   ASSERT_EQ(how(wall1).faces.size(), 1U);
>   EXPECT_EQ(how(wall1).faces[0], (FaceOrigin{NodeId{6}, 0})) << "and leads to the new drill";
>   EXPECT_EQ(state(kHole).state, State::Ok) << text_of(state(kHole));
>   c = count(history.head());
>   EXPECT_EQ(c.by_name, 4U);
>   // The field agrees: on the new wall the answer leads to H1's "wall", on the seat to "seat".
>   const auto program = compiled(history.head());
>   const Shape& now = history.head();
>   const auto owner_at = [&](const fg::Vec3& p) {
>     const fg::eval::Sample at = fg::query::probe(*program, p);
>     EXPECT_LE(std::abs(at.value), at.error_bound) << p.x << " " << p.y << " " << p.z;
>     return fg::graph::owner_of(now.features, now.graph, {NodeId{at.patch.node()}, at.patch.face()});
>   };
>   EXPECT_EQ(owner_at({5.0, 0.0, 0.0}).role, "wall");
>   EXPECT_EQ(owner_at({5.0, 0.0, 0.0}).feature, kHole);
>   EXPECT_EQ(owner_at({7.0, 0.0, 3.0}).role, "seat");
>   EXPECT_EQ(owner_at({9.0, 0.0, 4.5}).role, "counterbore_wall");
>   // One undo takes the whole rebuild back.
>   ASSERT_TRUE(history.undo());
>   EXPECT_EQ(how(wall1).faces[0], (FaceOrigin{kDrill, 0}));
>
>   // Every reference was resolved in one of the four ways. There is no fifth.
>   EXPECT_EQ(total.by_name + total.waiting + total.missing + total.not_found, resolved);
>   EXPECT_EQ(total.not_found, 0U);
>   std::cout << "[ features ] " << resolved << " references resolved: " << total.by_name
>             << " by name, " << total.waiting << " waiting, " << total.missing << " missing, "
>             << total.not_found << " not found, 0 by a guess (the resolver has no such way)\n";
> }
>
> // ------------------------------------------------------------------- criterion 28: coverage
> std::string data(const std::string& name) { return std::string(FG_TEST_DATA_DIR) + "/" + name; }
>
> TEST(FeatureLayer, EverySurfaceIsInAFeatureOrListedAsUnrecognised) {
>   struct Model {
>     std::string name;
>     Shape shape;
>     std::shared_ptr<const fg::compile::Program> program;
>     std::uint64_t faces = 0;  // counted here, from the leaves
>   };
>   std::vector<Model> models;
>   // Shapes built here, with features.
>   for (const auto& [name, shape] :
>        {std::pair<const char*, Shape>{"the block with a hole", block_with_hole()},
>         {"the plate with two holes", plate_with_two_holes()}}) {
>     models.push_back({name, shape, compiled(shape), 0});
>   }
>   // Files: a shape without features, and imported solids with a feature declared by hand on a
>   // face of each solid.
>   const auto engine = fg::api::Engine::create();
>   for (const char* file :
>        {"shape/one_of_everything.shape.json", "step/box.stp", "step/bracket.stp",
>         "step/assembly_nauo.stp", "step/bracket_bspline.stp", "step/cone_bare_apex.stp"}) {
>     const auto job = engine->load_file(data(file));
>     ASSERT_EQ(job->wait(), fg::api::JobState::Succeeded) << file << ": " << job->failure();
>     const auto scene = job->scene();
>     ASSERT_NE(scene->program, nullptr) << file;
>     Model m{file, Shape{scene->graph, scene->root, scene->features}, scene->program, 0};
>     for (const fg::api::SceneSolid& solid : scene->solids) {
>       Feature f;
>       f.name = "by hand";
>       f.kind = "other";
>       f.faces = {{"face", 1, {solid.node, 0}}};
>       must(m.shape, {fg::graph::DeclareFeature{f}});
>     }
>     models.push_back(std::move(m));
>   }
>
>   for (Model& m : models) {
>     SCOPED_TRACE(m.name);
>     ASSERT_NE(m.program, nullptr);
>     std::set<std::uint64_t> counted;
>     for (const fg::compile::Leaf& leaf : m.program->leaves) {
>       if (!counted.insert(leaf.source.v).second) {
>         continue;
>       }
>       if (leaf.kind == fg::compile::LeafKind::FaceSet) {
>         m.faces += m.program->face_sets[leaf.resource]->info().faces;
>       } else {
>         const auto shape = static_cast<fg::prim::Shape>(leaf.kind);
>         m.faces += static_cast<std::uint64_t>(fg::prim::face_count(shape));
>         // A cap of a cone that is a tip is no face.
>         if (leaf.kind == fg::compile::LeafKind::Cone) {
>           m.faces -= (leaf.params[0] > 0.0 ? 0 : 1) + (leaf.params[1] > 0.0 ? 0 : 1);
>         }
>       }
>     }
>     const fg::feature::Coverage c = fg::feature::coverage(m.shape, *m.program);
>     EXPECT_EQ(c.in_features.size() + c.unrecognised.size(), m.faces) << "none is in neither";
>     std::set<FaceOrigin> seen;
>     for (const auto& f : c.in_features) {
>       EXPECT_TRUE(seen.insert(f.face).second) << "a face is listed twice";
>       EXPECT_NE(f.owner.feature.v, 0U);
>       EXPECT_NE(m.shape.features.find(f.owner.feature), nullptr);
>       // The quick lookup and the full list agree.
>       const fg::graph::Owner one = fg::graph::owner_of(m.shape.features, m.shape.graph, f.face);
>       EXPECT_EQ(one.feature, f.owner.feature);
>       EXPECT_EQ(one.role, f.owner.role);
>     }
>     for (const auto& f : c.unrecognised) {
>       EXPECT_TRUE(seen.insert(f.face).second) << "a face is in both lists";
>       EXPECT_EQ(f.owner.feature.v, 0U);
>       EXPECT_EQ(fg::graph::owner_of(m.shape.features, m.shape.graph, f.face).feature.v, 0U);
>     }
>     std::cout << "[ features ] coverage of " << m.name << ": " << m.faces << " faces, "
>               << c.in_features.size() << " in a feature, " << c.unrecognised.size()
>               << " unrecognised\n";
>   }
>   // The block with a hole is fully accounted for by its two features.
>   const fg::feature::Coverage whole = fg::feature::coverage(models[0].shape, *models[0].program);
>   EXPECT_EQ(whole.in_features.size(), 9U);
>   EXPECT_TRUE(whole.unrecognised.empty());
> }
>
> // A feature declared by hand on faces of an imported solid: the names resolve, a flat face is
> // looked at with the field, and what cannot be looked at is said, not passed.
> TEST(FeatureLayer, AFeatureOnAnImportedSolidIsCheckedAsFarAsTheFieldAllows) {
>   const auto engine = fg::api::Engine::create();
>   const auto job = engine->load_file(data("step/box.stp"));
>   ASSERT_EQ(job->wait(), fg::api::JobState::Succeeded);
>   const auto scene = job->scene();
>   ASSERT_EQ(scene->solids.size(), 1U);
>   const NodeId solid = scene->solids[0].node;
>   Shape shape{scene->graph, scene->root, {}};
>   Feature pad;
>   pad.name = "pad";
>   pad.kind = "other";
>   pad.faces = {{"face", 1, {solid, 0}}, {"face", 2, {solid, 5}}};
>   Feature bore;
>   bore.name = "not a hole";
>   bore.kind = "hole";
>   bore.faces = {{"wall", 1, {solid, 1}}};
>   Feature lost;
>   lost.name = "lost";
>   lost.kind = "other";
>   lost.faces = {{"face", 1, {solid, 6}}};  // the box has faces 0 to 5
>   must(shape, {fg::graph::DeclareFeature{pad}, fg::graph::DeclareFeature{bore},
>                fg::graph::DeclareFeature{lost}});
>   const std::vector<fg::feature::Status> states = fg::feature::check(shape, scene->program.get());
>   ASSERT_EQ(states.size(), 3U);
>   EXPECT_EQ(states[0].state, State::Ok) << text_of(states[0]);
>   EXPECT_GT(states[0].faces[0].shown, 0U);
>   EXPECT_GT(states[0].faces[1].shown, 0U);
>   EXPECT_EQ(states[1].state, State::NotChecked) << text_of(states[1]);
>   EXPECT_EQ(states[2].state, State::Broken) << text_of(states[2]);
>   EXPECT_NE(states[2].what.find("does not have"), std::string::npos) << states[2].what;
> }
>
> }  // namespace
> ```
<!-- context:end -->

## Connections
- [[A narrow break-out can be missed holes of 30.01 and 30.05 mm in the 30 mm block are called ok, 30.2 mm is reported as changed]] - `references` [INFERRED]
- [[Criterion 25 passes on the wall at most 2.6e-15 mm before and 5.3e-15 mm after the edit, 17,300 far points with 0 differing in any bit, undo gives the first file back byte for byte]] - `references` [INFERRED]
- [[Criterion 26 passes the 35 mm hole reports changed (open on 24 of 72 sides) with where and remedy; 60 mm reports broken]] - `references` [INFERRED]
- [[Criterion 27 passes waiting, missing and not found as stated; wall still resolves after the rebuild as a counterbored hole; 16 references, 0 by a guess]] - `references` [INFERRED]
- [[Criterion 28 passes on eight models every face is in a feature or unrecognised, none in both and none in neither]] - `references` [INFERRED]
- [[Numbers_2]] - `imports` [EXTRACTED]
- [[TEST()_3]] - `contains` [EXTRACTED]
- [[algorithm]] - `imports` [EXTRACTED]
- [[block_with_hole()]] - `contains` [EXTRACTED]
- [[check_7]] - `imports` [EXTRACTED]
- [[cmath]] - `imports` [EXTRACTED]
- [[compiled()]] - `contains` [EXTRACTED]
- [[cstdlib]] - `imports` [EXTRACTED]
- [[cstring]] - `imports` [EXTRACTED]
- [[data()]] - `contains` [EXTRACTED]
- [[engine.h]] - `imports` [EXTRACTED]
- [[feature.h]] - `imports` [EXTRACTED]
- [[fg_tests smoke, core, part21, reader, reader fuzz, real files, spline, API, report, CLI, interval, primitive, graph, compile, evaluator, kernel, face set, solid leaf, assembly, determinism, s_6b2dce06]] - `references` [EXTRACTED]
- [[filesystem]] - `imports` [EXTRACTED]
- [[fstream]] - `imports` [EXTRACTED]
- [[gtest]] - `imports` [EXTRACTED]
- [[history.h]] - `imports` [EXTRACTED]
- [[iostream]] - `imports` [EXTRACTED]
- [[must()]] - `contains` [EXTRACTED]
- [[plate_with_two_holes()]] - `contains` [EXTRACTED]
- [[program.h]] - `imports` [EXTRACTED]
- [[query.h]] - `imports` [EXTRACTED]
- [[random]] - `imports` [EXTRACTED]
- [[same_bits()_1]] - `contains` [EXTRACTED]
- [[set_12]] - `imports` [EXTRACTED]
- [[shape.h]] - `imports` [EXTRACTED]
- [[sstream]] - `imports` [EXTRACTED]
- [[status_of()]] - `contains` [EXTRACTED]
- [[stored()]] - `contains` [EXTRACTED]
- [[string_141]] - `imports` [EXTRACTED]
- [[text_of()_1]] - `contains` [EXTRACTED]
- [[vector_155]] - `imports` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_225
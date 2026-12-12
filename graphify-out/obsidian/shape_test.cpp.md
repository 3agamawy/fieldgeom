---
source_file: "tests/shape_test.cpp"
type: "code"
community: "Community 225"
location: "L1"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_225
---

# shape_test.cpp

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

File [tests/shape_test.cpp](vscode://file/C:/Users/3agamawy/fieldgeom/tests/shape_test.cpp) · 473 lines

Recent commits:

- 2026-12-11 · `1777200ea` · Phase 1 up to Gate 1: steps 1 to 7, shapes in Python, viewer sizes, five planned steps
- 2026-12-05 · `bd78b524d` · graph: the shape file, a graph saved as JSON and read back strictly

Opening comment:

```cpp
// Fields without STEP (P2 criterion 23, docs/specs/P2.md, section 10): a shape file is the graph
// in one fixed form of JSON. A saved shape reads back as the same shape, and whatever is damaged
// or unknown is refused with a message that names the problem.
```

> [!abstract]- Full source (473 lines)
> ```cpp
> // Fields without STEP (P2 criterion 23, docs/specs/P2.md, section 10): a shape file is the graph
> // in one fixed form of JSON. A saved shape reads back as the same shape, and whatever is damaged
> // or unknown is refused with a message that names the problem.
> #include <gtest/gtest.h>
>
> #include <bit>
> #include <cstdint>
> #include <cstdlib>
> #include <filesystem>
> #include <fstream>
> #include <iostream>
> #include <random>
> #include <sstream>
> #include <string>
> #include <vector>
>
> #include "fieldgeom/compile/program.h"
> #include "fieldgeom/core/json.h"
> #include "fieldgeom/core/json_value.h"
> #include "fieldgeom/eval/evaluator.h"
> #include "fieldgeom/graph/shape.h"
>
> namespace {
>
> using fg::JsonError;
> using fg::JsonValue;
> using fg::graph::Kind;
> using fg::graph::NodeId;
> using fg::graph::Scalar;
> using fg::graph::Shape;
>
> std::uint64_t bits(double v) { return std::bit_cast<std::uint64_t>(v); }
>
> // ------------------------------------------------------------------------------ the JSON reader
> TEST(JsonReader, ReadsEveryKindOfValue) {
>   JsonValue v;
>   JsonError e;
>   ASSERT_TRUE(
>       fg::parse_json("\xEF\xBB\xBF {\"a\": [1, -2.5, 3e2, true, false, null], \"b\": {\"c\": "
>                      "\"x\"}, \"n\": 18446744073709551615}\n",
>                      v, e))
>       << e.message;
>   ASSERT_EQ(v.type, JsonValue::Type::Object);
>   ASSERT_EQ(v.members.size(), 3U);
>   EXPECT_EQ(v.members[0].first, "a");
>   const JsonValue& a = *v.get("a");
>   ASSERT_EQ(a.items.size(), 6U);
>   EXPECT_TRUE(a.items[0].is_count);
>   EXPECT_EQ(a.items[0].count, 1U);
>   EXPECT_EQ(a.items[1].number, -2.5);
>   EXPECT_FALSE(a.items[1].is_count);
>   EXPECT_EQ(a.items[2].number, 300.0);
>   EXPECT_FALSE(a.items[2].is_count);
>   EXPECT_TRUE(a.items[3].flag);
>   EXPECT_EQ(a.items[4].type, JsonValue::Type::Bool);
>   EXPECT_EQ(a.items[5].type, JsonValue::Type::Null);
>   EXPECT_EQ(v.get("b")->get("c")->text, "x");
>   EXPECT_EQ(v.get("n")->count, 18446744073709551615ULL);
>   EXPECT_EQ(v.get("missing"), nullptr);
> }
>
> TEST(JsonReader, TextReadsBackAsItWasWritten) {
>   for (const std::string& text :
>        {std::string("plain"), std::string("quote \" slash \\ tab \t line \n"),
>         std::string("<script>"), std::string("\x01\x1f"),
>         std::string("gr\xC3\xB6\xC3\x9F"
>                     "e"),
>         std::string("\xE2\x8C\x80 10"), std::string("\xF0\x9F\x94\xA9"), std::string()}) {
>     JsonValue v;
>     JsonError e;
>     ASSERT_TRUE(fg::parse_json(fg::json_string(text), v, e)) << text << ": " << e.message;
>     EXPECT_EQ(v.text, text);
>   }
>   JsonValue v;
>   JsonError e;
>   ASSERT_TRUE(fg::parse_json("\"\\u00e9 \\ud83d\\udd29 \\/\"", v, e)) << e.message;
>   EXPECT_EQ(v.text, "\xC3\xA9 \xF0\x9F\x94\xA9 /");
> }
>
> TEST(JsonReader, ANumberReadsBackToTheSameBits) {
>   std::mt19937_64 rng(0x5eed'2b23);
>   int checked = 0;
>   for (int i = 0; i < 200000; ++i) {
>     // Any float64 at all: the bits come straight from the generator.
>     const double x = std::bit_cast<double>(rng());
>     if (!(x == x) || x - x != 0.0) {
>       continue;
>     }
>     fg::JsonWriter w;
>     w.exact(x);
>     std::string text = w.take();
>     JsonValue v;
>     JsonError e;
>     ASSERT_TRUE(fg::parse_json(text, v, e)) << text << ": " << e.message;
>     ASSERT_EQ(bits(v.number), bits(x)) << text;
>     ++checked;
>   }
>   EXPECT_GT(checked, 190000);
>   // Minus zero keeps its sign where it is asked to, and loses it in a report.
>   fg::JsonWriter exact;
>   exact.exact(-0.0);
>   EXPECT_EQ(exact.take(), "-0\n");
>   fg::JsonWriter plain;
>   plain.number(-0.0);
>   EXPECT_EQ(plain.take(), "0\n");
> }
>
> TEST(JsonReader, WhatIsNotJsonIsRefusedWithThePlace) {
>   struct Case {
>     const char* text;
>     std::uint32_t line;
>     const char* reason;
>   };
>   const Case cases[] = {
>       {"", 1, "empty"},
>       {"   \n  ", 2, "empty"},
>       {"{\"a\": 1,}", 1, "member name"},
>       {"[1, 2", 1, "ends inside an array"},
>       {"{\"a\": 1", 1, "ends inside an object"},
>       {"{\"a\" 1}", 1, "colon"},
>       {"{\"a\": 1, \"a\": 2}", 1, "used twice"},
>       {"[1,\n 2,\n 03]", 3, "zero"},
>       {"[1.]", 1, "decimal point"},
>       {"[1e]", 1, "exponent"},
>       {"[-]", 1, "digit"},
>       {"[1e999]", 1, "float64"},
>       {"[NaN]", 1, "not a JSON value"},
>       {"[Infinity]", 1, "not a JSON value"},
>       {"\"abc", 1, "ends inside a string"},
>       {"\"a\\x\"", 1, "escape"},
>       {"\"a\\u12\"", 1, "\\u escape"},
>       {"\"\\ud83d\"", 1, "pair"},
>       {"\"\\udd29\"", 1, "pair"},
>       {"\"tab\there\"", 1, "control character"},
>       {"\"\xC3\"", 1, "UTF-8"},
>       {"\"\xC0\xAF\"", 1, "UTF-8"},
>       {"\"\xED\xA0\x80\"", 1, "UTF-8"},
>       {"1 2", 1, "follows the end"},
>       {"{} x", 1, "follows the end"},
>       {"tru", 1, "not a JSON value"},
>       {"'a'", 1, "not a JSON value"},
>   };
>   for (const Case& c : cases) {
>     JsonValue v;
>     JsonError e;
>     EXPECT_FALSE(fg::parse_json(c.text, v, e)) << c.text;
>     EXPECT_EQ(e.line, c.line) << c.text;
>     EXPECT_GE(e.column, 1U) << c.text;
>     EXPECT_NE(e.message.find(c.reason), std::string::npos) << c.text << ": " << e.message;
>   }
>   // Limits: depth and size.
>   JsonValue v;
>   JsonError e;
>   EXPECT_FALSE(fg::parse_json(std::string(100, '[') + std::string(100, ']'), v, e));
>   EXPECT_NE(e.message.find("levels"), std::string::npos) << e.message;
>   EXPECT_TRUE(fg::parse_json(std::string(60, '[') + std::string(60, ']'), v, e)) << e.message;
>   fg::JsonLimits small;
>   small.max_bytes = 8;
>   EXPECT_FALSE(fg::parse_json("[1, 2, 3, 4]", v, e, small));
>   EXPECT_NE(e.message.find("longer"), std::string::npos) << e.message;
> }
>
> // ---------------------------------------------------------------------------------- the shapes
> // The block of the hole test (criterion 25): 40 x 30 x 12, minus a through hole whose diameter
> // is a named parameter. The drill is longer than the block is thick: features overlap.
> Shape block_with_hole() {
>   Shape s;
>   fg::graph::Graph& g = s.graph;
>   const fg::graph::ParamId d = g.add_param("hole_diameter", 10.0);
>   const NodeId block = g.add(Kind::Box, {}, {40.0, 30.0, 12.0}, "block");
>   const NodeId drill = g.add(Kind::Cylinder, {}, {Scalar(d), 20.0}, "drill");
>   s.root = g.add(Kind::Difference, {block, drill}, {}, "block with hole");
>   return s;
> }
>
> // One node of every kind that is accepted, with numbers and names that are easy to get wrong.
> Shape one_of_everything() {
>   Shape s;
>   fg::graph::Graph& g = s.graph;
>   const fg::graph::ParamId r = g.add_param("ball \"\xC3\x98\" <mm>", 0.1 + 0.2);
>   const fg::graph::ParamId unused = g.add_param("", 1e-300);
>   (void)unused;
>   const NodeId ball = g.add(Kind::Sphere, {}, {Scalar(r)}, "ball");
>   const NodeId box = g.add(Kind::Box, {}, {4.0, 5.5, 123456789.12345679});
>   const NodeId rod = g.add(Kind::Cylinder, {}, {2.0, 9.0});
>   const NodeId pill = g.add(Kind::Capsule, {}, {1.5, 4.0});
>   const NodeId tip = g.add(Kind::Cone, {}, {3.0, 0.0, 2.0});
>   const NodeId ring = g.add(Kind::Torus, {}, {6.0, 1.0});
>   const NodeId floor = g.add(Kind::Plane, {}, {0.0, 0.0, 1.0, -0.25});
>   const NodeId moved = g.add(Kind::Transform, {rod}, {-0.0, 2.0, 3.0});
>   const NodeId turned =
>       g.add(Kind::Transform, {pill}, {1.0, 2.0, 3.0, 0.0, 1.0, 0.0, -1.0, 0.0, 0.0, 0.0, 0.0, 1.0});
>   const NodeId scaled = g.add(Kind::Scale, {tip}, {2.5});
>   const NodeId grown = g.add(Kind::Offset, {ball}, {0.5});
>   const NodeId both = g.add(Kind::Union, {box, moved, turned, scaled, ring}, {});
>   const NodeId cut = g.add(Kind::Intersection, {both, floor}, {});
>   const NodeId outside = g.add(Kind::Complement, {grown}, {});
>   s.root = g.add(Kind::Intersection, {cut, outside}, {}, "everything");
>   // A suppressed input of a Boolean is left out, and says so in the file.
>   fg::graph::Node off = *g.find(ring);
>   off.suppressed = true;
>   g = g.with_node(off);
>   return s;
> }
>
> std::vector<fg::Vec3> points(int count, std::uint64_t seed, double reach) {
>   std::mt19937_64 rng(seed);
>   const auto unit = [&rng] { return static_cast<double>(rng() >> 11) * 0x1.0p-53; };
>   std::vector<fg::Vec3> out;
>   for (int i = 0; i < count; ++i) {
>     const double x = (2.0 * unit() - 1.0) * reach;
>     const double y = (2.0 * unit() - 1.0) * reach;
>     const double z = (2.0 * unit() - 1.0) * reach;
>     out.push_back({x, y, z});
>   }
>   return out;
> }
>
> bool same_bits(const fg::eval::Sample& a, const fg::eval::Sample& b) {
>   return bits(a.value) == bits(b.value) && bits(a.error_bound) == bits(b.error_bound) &&
>          bits(a.gradient.x) == bits(b.gradient.x) && bits(a.gradient.y) == bits(b.gradient.y) &&
>          bits(a.gradient.z) == bits(b.gradient.z) && a.patch == b.patch && a.status == b.status;
> }
>
> std::string stored(const std::string& name) {
>   std::ifstream in(std::string(FG_TEST_DATA_DIR) + "/shape/" + name, std::ios::binary);
>   std::stringstream text;
>   text << in.rdbuf();
>   return text.str();
> }
>
> TEST(Shape, SavedLoadedAndSavedAgainIsTheSameBytes) {
>   for (const Shape& built : {block_with_hole(), one_of_everything()}) {
>     const std::string first = fg::graph::to_json(built);
>     Shape loaded;
>     fg::Diagnostics found;
>     ASSERT_TRUE(fg::graph::from_json(first, loaded, found))
>         << (found.items().empty() ? first : found.items()[0].message);
>     EXPECT_TRUE(found.items().empty());
>     EXPECT_EQ(loaded, built);
>     EXPECT_EQ(fg::graph::to_json(loaded), first);
>     // The ids go on where they stopped: the next node of both gets the same id.
>     Shape a = built;
>     Shape b = loaded;
>     EXPECT_EQ(a.graph.add(Kind::Sphere, {}, {1.0}), b.graph.add(Kind::Sphere, {}, {1.0}));
>     EXPECT_EQ(a.graph.add_param("p", 1.0), b.graph.add_param("p", 1.0));
>   }
> }
>
> // The two shapes are also files under tests/data/shape, for the tool's tests and for people to
> // read. To store them again after a deliberate change, run the tests once with
> // FG_UPDATE_SHAPES=1 and read the difference before committing it.
> TEST(Shape, TheStoredFilesAreTheShapesBuiltInCode) {
> #ifdef _MSC_VER
> #pragma warning(push)
> #pragma warning(disable : 4996)  // getenv: read before any thread exists
> #endif
>   const char* const update = std::getenv("FG_UPDATE_SHAPES");
> #ifdef _MSC_VER
> #pragma warning(pop)
> #endif
>   const std::pair<const char*, Shape> shapes[] = {
>       {"block_with_hole.shape.json", block_with_hole()},
>       {"one_of_everything.shape.json", one_of_everything()},
>   };
>   for (const auto& [name, shape] : shapes) {
>     if (update != nullptr && std::string(update) == "1") {
>       const std::filesystem::path at = std::filesystem::path(FG_TEST_DATA_DIR) / "shape" / name;
>       std::filesystem::create_directories(at.parent_path());
>       std::ofstream(at, std::ios::binary) << fg::graph::to_json(shape);
>     }
>     EXPECT_EQ(stored(name), fg::graph::to_json(shape)) << name;
>   }
> }
>
> TEST(Shape, TheLoadedGraphProbesBitForBitLikeTheOneBuiltInCode) {
>   for (const Shape& built : {block_with_hole(), one_of_everything()}) {
>     Shape loaded;
>     fg::Diagnostics found;
>     ASSERT_TRUE(fg::graph::from_json(fg::graph::to_json(built), loaded, found));
>     const fg::compile::Compiled a = fg::compile::compile(built.graph, built.root);
>     const fg::compile::Compiled b = fg::compile::compile(loaded.graph, loaded.root);
>     ASSERT_NE(a.program, nullptr) << (a.diagnostics.empty() ? "" : a.diagnostics[0].message);
>     ASSERT_NE(b.program, nullptr);
>     int different = 0;
>     int certified = 0;
>     const std::vector<fg::Vec3> at = points(20000, 0x5eed'2b24, 30.0);
>     for (const fg::Vec3& p : at) {
>       const fg::eval::Sample x = fg::eval::evaluate(*a.program, p).sample;
>       const fg::eval::Sample y = fg::eval::evaluate(*b.program, p).sample;
>       different += same_bits(x, y) ? 0 : 1;
>       certified += x.status == fg::eval::Status::Certified ? 1 : 0;
>     }
>     EXPECT_EQ(different, 0);
>     std::cout << "[ shape    ] " << built.graph.find(built.root)->name << ": " << at.size()
>               << " points, 0 differ between the graph built in code and the one read back; "
>               << certified << " certified\n";
>   }
> }
>
> TEST(Shape, ANumberKeepsEveryBitAndMinusZeroItsSign) {
>   Shape s;
>   s.root = s.graph.add(Kind::Transform, {s.graph.add(Kind::Sphere, {}, {0.1})},
>                        {-0.0, 5e-324, 1.7976931348623157e308});
>   Shape loaded;
>   fg::Diagnostics found;
>   ASSERT_TRUE(fg::graph::from_json(fg::graph::to_json(s), loaded, found));
>   const std::vector<Scalar>& args = loaded.graph.find(loaded.root)->args;
>   ASSERT_EQ(args.size(), 3U);
>   EXPECT_EQ(bits(std::get<double>(args[0])), bits(-0.0));
>   EXPECT_EQ(bits(std::get<double>(args[1])), bits(5e-324));
>   EXPECT_EQ(bits(std::get<double>(args[2])), bits(1.7976931348623157e308));
> }
>
> // The text of the block, with one thing in it replaced.
> std::string edited(const std::string& from, const std::string& to) {
>   std::string text = fg::graph::to_json(block_with_hole());
>   const std::size_t at = text.find(from);
>   EXPECT_NE(at, std::string::npos) << "the test looks for " << from << " in:\n" << text;
>   if (at != std::string::npos) {
>     text.replace(at, from.size(), to);
>   }
>   return text;
> }
>
> TEST(Shape, EveryDamagedOrUnknownInputIsRefusedWithItsReason) {
>   struct Case {
>     std::string text;
>     const char* code;
>     const char* reason;  // part of the message
>   };
>   const std::string whole = fg::graph::to_json(block_with_hole());
>   const std::string cycle =
>       "{\"fieldgeom_shape\": 1, \"root\": 1, \"nodes\": [{\"id\": 1, \"kind\": \"union\", "
>       "\"inputs\": [2]}, {\"id\": 2, \"kind\": \"union\", \"inputs\": [1]}]}";
>   const Case cases[] = {
>       {"", "shape.syntax", "empty"},
>       {whole.substr(0, whole.size() / 2), "shape.syntax", "ends"},
>       {"ISO-10303-21;\nHEADER;\n", "shape.syntax", "not a JSON value"},
>       {edited("\"value\": 10", "\"value\": NaN"), "shape.syntax", "line 6"},
>       {edited("\"id\": 2, \"kind\"", "\"id\": 2, \"id\": 2, \"kind\""), "shape.syntax", "twice"},
>       {"[1, 2, 3]", "shape.not_a_shape", "schema_version"},
>       {"{\"nodes\": []}", "shape.not_a_shape", "schema_version"},
>       {edited("\"schema_version\": 1", "\"schema_version\": 2"), "shape.version", "version 2"},
>       {edited("\"schema_version\": 1", "\"schema_version\": \"1\""), "shape.version", "whole"},
>       {edited("\"units\": \"mm\"", "\"units\": \"inch\""), "shape.units", "millimetres"},
>       {edited("\"root\": 3,", "\"root\": 3,\n  \"colour\": \"red\","), "shape.unknown_member",
>        "colour"},
>       {edited("\"name\": \"block\"", "\"nmae\": \"block\""), "shape.unknown_member", "nmae"},
>       {edited("\"root\": 3,", ""), "shape.missing", "root"},
>       {edited("\"kind\": \"box\", ", ""), "shape.missing", "kind"},
>       {edited("\"root\": 3", "\"root\": 99"), "shape.root", "99"},
>       {edited("\"root\": 3", "\"root\": 1.5"), "shape.value", "whole number"},
>       {edited("\"kind\": \"box\"", "\"kind\": \"cube\""), "shape.kind", "cube"},
>       {edited("[40, 30, 12]", "[40, \"30\", 12]"), "shape.value", "node #1"},
>       {edited("[40, 30, 12]", "\"40 30 12\""), "shape.value", "a list"},
>       {edited("{\"param\": 1}", "{\"param\": 7}"), "shape.reference", "parameter #7"},
>       {edited("\"inputs\": [1, 2]", "\"inputs\": [1, 9]"), "shape.reference", "node #9"},
>       {edited("\"id\": 2, \"kind\"", "\"id\": 1, \"kind\""), "shape.ids", "increasing"},
>       {edited("\"id\": 1, \"kind\"", "\"id\": 0, \"kind\""), "shape.value", "from 1"},
>       {edited("\"root\": 3,", "\"root\": 3,\n  \"next_ids\": [2, 2],"), "shape.ids", "in use"},
>       {edited("\"name\": \"drill\"", "\"name\": \"drill\", \"resources\": [\"abc\"]"),
>        "shape.value", "64 hexadecimal"},
>       {edited("\"name\": \"drill\"", "\"name\": \"drill\", \"suppressed\": 1"), "shape.value",
>        "true or false"},
>       {edited("[40, 30, 12]", "[40, 30]"), "graph.args", "3"},
>       {edited("\"kind\": \"difference\"", "\"kind\": \"sweep\""), "shape.reserved", "sweep"},
>       {cycle, "graph.", ""},
>   };
>   int index = 0;
>   for (const Case& c : cases) {
>     const Shape before = block_with_hole();
>     Shape out = before;
>     fg::Diagnostics found;
>     EXPECT_FALSE(fg::graph::from_json(c.text, out, found)) << "case " << index;
>     EXPECT_EQ(out, before) << "case " << index << ": a refused file changed the shape";
>     EXPECT_TRUE(found.has_errors()) << "case " << index;
>     bool named = false;
>     std::string all;
>     for (const fg::Diagnostic& d : found.items()) {
>       all += d.code + ": " + d.message + "\n";
>       named = named || (d.code.rfind(c.code, 0) == 0 &&
>                         d.message.find(c.reason) != std::string::npos && !d.effect.empty());
>     }
>     EXPECT_TRUE(named) << "case " << index << " wants " << c.code << " with \"" << c.reason
>                        << "\", got:\n"
>                        << all;
>     ++index;
>   }
>   // One file, several faults: all of them are named at once.
>   Shape out;
>   fg::Diagnostics found;
>   std::string two = edited("\"kind\": \"box\"", "\"kind\": \"cube\"");
>   two.replace(two.find("\"units\": \"mm\""), 13, "\"units\": \"m\"");
>   EXPECT_FALSE(fg::graph::from_json(two, out, found));
>   EXPECT_EQ(found.count("shape.kind"), 1U);
>   EXPECT_EQ(found.count("shape.units"), 1U);
> }
>
> TEST(Shape, WhatIsLeftOutOrOutOfOrderIsStillRead) {
>   // Written by hand: members in another order, nothing optional, an explicit false.
>   const std::string text =
>       "{\"nodes\": [{\"kind\": \"sphere\", \"args\": [8], \"id\": 5, \"suppressed\": false}],\n"
>       " \"root\": 5, \"fieldgeom_shape\": 1}";
>   Shape loaded;
>   fg::Diagnostics found;
>   ASSERT_TRUE(fg::graph::from_json(text, loaded, found));
>   EXPECT_EQ(loaded.root, NodeId{5});
>   // Saved, it is in the one form, and the next node gets id 6.
>   const std::string saved = fg::graph::to_json(loaded);
>   EXPECT_NE(saved.find("\"units\": \"mm\""), std::string::npos);
>   EXPECT_EQ(saved.find("next_ids"), std::string::npos);
>   EXPECT_EQ(loaded.graph.add(Kind::Sphere, {}, {1.0}), NodeId{6});
>   EXPECT_TRUE(fg::graph::looks_like_shape(text));
>   EXPECT_TRUE(fg::graph::looks_like_shape("\xEF\xBB\xBF \n{"));
>   EXPECT_FALSE(fg::graph::looks_like_shape("ISO-10303-21;"));
>   EXPECT_FALSE(fg::graph::looks_like_shape(""));
> }
>
> TEST(Shape, CorruptedCopiesNeverCrashAndAreNeverHalfRead) {
>   const std::string whole = fg::graph::to_json(one_of_everything());
>   std::mt19937_64 rng(0x5eed'2b25);
>   int refused = 0;
>   int read = 0;
>   int changed = 0;
>   const int copies = 20000;
>   for (int i = 0; i < copies; ++i) {
>     std::string text = whole;
>     const int edits = 1 + static_cast<int>(rng() % 3);
>     for (int k = 0; k < edits; ++k) {
>       const std::size_t at = static_cast<std::size_t>(rng() % text.size());
>       switch (rng() % 4) {
>         case 0:
>           text[at] = static_cast<char>(rng() % 256);
>           break;
>         case 1:
>           text.erase(at, 1 + static_cast<std::size_t>(rng() % 4));
>           break;
>         case 2:
>           text.insert(at, 1, "{}[]\",:0-9e.x"[rng() % 14]);
>           break;
>         default:
>           text.resize(at);
>           break;
>       }
>       if (text.empty()) {
>         break;
>       }
>     }
>     Shape out;
>     fg::Diagnostics found;
>     if (!fg::graph::from_json(text, out, found)) {
>       ++refused;
>       ASSERT_TRUE(found.has_errors()) << "refused without a reason:\n" << text;
>       ASSERT_EQ(out, Shape{}) << "a refused file left something behind";
>       continue;
>     }
>     // What is read is a whole shape: it saves, and the saved text reads back as the same.
>     ++read;
>     const std::string saved = fg::graph::to_json(out);
>     Shape again;
>     fg::Diagnostics second;
>     ASSERT_TRUE(fg::graph::from_json(saved, again, second)) << text;
>     ASSERT_EQ(fg::graph::to_json(again), saved);
>     changed += saved == whole ? 0 : 1;
>   }
>   EXPECT_EQ(refused + read, copies);
>   std::cout << "[ shape    ] " << copies << " corrupted copies: " << refused
>             << " refused with a reason, " << read << " read as a whole shape (" << changed
>             << " of them a different shape, such as another number)\n";
> }
>
> }  // namespace
> ```
<!-- context:end -->

## Connections
- [[Criterion 23 passes the same bytes after save, load, save; 20,000 points per shape with 0 samples differing in any bit; 29 kinds of bad input refused]] - `references` [INFERRED]
- [[Of 20,000 damaged copies of a shape file 19,645 were refused and none crashed; 355 read as a whole shape, 211 of them a different one]] - `references` [INFERRED]
- [[P2 criterion 23 a saved shape reads back as the same shape]] - `references` [INFERRED]
- [[TEST()_46]] - `contains` [EXTRACTED]
- [[bit]] - `imports` [EXTRACTED]
- [[bits()_2]] - `contains` [EXTRACTED]
- [[block_with_hole()_2]] - `contains` [EXTRACTED]
- [[cstdint]] - `imports` [EXTRACTED]
- [[cstdlib]] - `imports` [EXTRACTED]
- [[edited()_2]] - `contains` [EXTRACTED]
- [[evaluator.h]] - `imports` [EXTRACTED]
- [[filesystem]] - `imports` [EXTRACTED]
- [[fstream]] - `imports` [EXTRACTED]
- [[gtest]] - `imports` [EXTRACTED]
- [[iostream]] - `imports` [EXTRACTED]
- [[json.h]] - `imports` [EXTRACTED]
- [[json_value.h]] - `imports` [EXTRACTED]
- [[one_of_everything()]] - `contains` [EXTRACTED]
- [[points()]] - `contains` [EXTRACTED]
- [[program.h]] - `imports` [EXTRACTED]
- [[random]] - `imports` [EXTRACTED]
- [[same_bits()_4]] - `contains` [EXTRACTED]
- [[shape.h]] - `imports` [EXTRACTED]
- [[sstream]] - `imports` [EXTRACTED]
- [[stored()_1]] - `contains` [EXTRACTED]
- [[string_148]] - `imports` [EXTRACTED]
- [[vector_167]] - `imports` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_225
---
source_file: "tests/shape_fingerprint_test.cpp"
type: "code"
community: "Community 225"
location: "L1"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_225
---

# shape_fingerprint_test.cpp

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

File [tests/shape_fingerprint_test.cpp](vscode://file/C:/Users/3agamawy/fieldgeom/tests/shape_fingerprint_test.cpp) · 331 lines

Recent commits:

- 2026-12-07 · `70e0d8966` · The fingerprint of a design: one formula straight from the graph, and a code

Opening comment:

```cpp
// Tests for the fingerprint of a part that was designed here (docs/DECISIONS.md, U30): one formula,
// straight from the graph, and a code that stays the same when the part is moved or turned.
```

> [!abstract]- Full source (331 lines)
> ```cpp
> // Tests for the fingerprint of a part that was designed here (docs/DECISIONS.md, U30): one formula,
> // straight from the graph, and a code that stays the same when the part is moved or turned.
> #include <gtest/gtest.h>
>
> #include <algorithm>
> #include <cctype>
> #include <cmath>
> #include <cstdlib>
> #include <fstream>
> #include <iostream>
> #include <random>
> #include <sstream>
> #include <string>
> #include <vector>
>
> #include "fieldgeom/compile/program.h"
> #include "fieldgeom/eval/evaluator.h"
> #include "fieldgeom/graph/fingerprint.h"
> #include "fieldgeom/graph/shape.h"
>
> namespace {
>
> using fg::Frame3;
> using fg::Vec3;
> using fg::graph::Fingerprint;
> using fg::graph::fingerprint;
> using fg::graph::Graph;
> using fg::graph::Kind;
> using fg::graph::NodeId;
> using fg::graph::Scalar;
>
> constexpr double kChange = 0.001;
> const char* const kFiles[] = {"block_with_hole", "block_with_hole_feature", "demo_block",
>                               "rc_chassis"};
>
> struct Part {
>   Graph graph;
>   NodeId root;
> };
>
> Part part_of(const std::string& name) {
>   std::ifstream in(std::string(FG_TEST_DATA_DIR) + "/shape/" + name + ".shape.json",
>                    std::ios::binary);
>   std::ostringstream all;
>   all << in.rdbuf();
>   fg::graph::Shape shape;
>   fg::Diagnostics found;
>   EXPECT_TRUE(fg::graph::from_json(all.str(), shape, found)) << name;
>   return {shape.graph, shape.root};
> }
>
> // One of every kind that has a formula, turned, scaled, grown and cut. No symmetry.
> Part everything() {
>   Part p;
>   Graph& g = p.graph;
>   const double c = std::cos(0.4);
>   const double s = std::sin(0.4);
>   const auto at = [&g](NodeId n, double x, double y, double z) {
>     return g.add(Kind::Transform, {n}, {x, y, z});
>   };
>   const NodeId block = g.add(Kind::Box, {}, {40.0, 30.0, 12.0}, "block");
>   const NodeId leaning =
>       g.add(Kind::Transform, {g.add(Kind::Cylinder, {}, {7.0, 50.0}, "leaning hole")},
>             {5.0, 3.0, 1.0, c, 0.0, -s, 0.0, 1.0, 0.0, s, 0.0, c});
>   const NodeId round_box = g.add(Kind::Offset, {g.add(Kind::Box, {}, {8.0, 6.0, 10.0})}, {1.5});
>   const NodeId round_rod = g.add(Kind::Offset, {g.add(Kind::Cylinder, {}, {6.0, 9.0})}, {1.0});
>   const NodeId cone = g.add(Kind::Cone, {}, {9.0, 3.0, 8.0}, "cone");
>   const NodeId ring = g.add(Kind::Torus, {}, {12.0, 3.0}, "ring");
>   const NodeId pill = g.add(Kind::Scale, {g.add(Kind::Capsule, {}, {2.0, 5.0})}, {2.0}, "pill");
>   const NodeId ball = g.add(Kind::Sphere, {}, {9.0}, "ball\nwith # in its name");
>   const NodeId body = g.add(Kind::Union,
>                             {block, at(round_box, -12, 4, 9), at(cone, 8, -6, 10),
>                              at(ring, -4, -6, 6), at(round_rod, 14, 8, 8)},
>                             {});
>   const NodeId cut = g.add(Kind::Difference, {body, leaning, at(ball, 17, -12, 6)}, {});
>   const NodeId below = g.add(Kind::Plane, {}, {0.0, 0.6, 0.8, 16.0}, "slanted cut");
>   const NodeId not_pill = g.add(Kind::Complement, {at(pill, -15, -10, 3)}, {});
>   p.root = g.add(Kind::Intersection, {cut, below, not_pill}, {}, "everything");
>   return p;
> }
>
> std::vector<std::pair<std::string, Part>> parts() {
>   std::vector<std::pair<std::string, Part>> out;
>   for (const char* f : kFiles) out.emplace_back(f, part_of(f));
>   out.emplace_back("everything", everything());
>   return out;
> }
>
> double any(std::mt19937_64& rng) { return static_cast<double>(rng() >> 11) * 0x1.0p-52 - 1.0; }
>
> NodeId placed(Graph& g, NodeId n, const Frame3& f) {
>   return g.add(Kind::Transform, {n},
>                {f.origin.x, f.origin.y, f.origin.z, f.x.x, f.x.y, f.x.z, f.y.x, f.y.y, f.y.z, f.z.x,
>                 f.z.y, f.z.z});
> }
> Frame3 any_place(std::mt19937_64& rng) {
>   Frame3 f;
>   double skew = 0.0;
>   while (!make_frame({1000.0 * any(rng), 1000.0 * any(rng), 1000.0 * any(rng)},
>                      {any(rng), any(rng), any(rng)}, {any(rng), any(rng), any(rng)}, f, skew)) {
>   }
>   return f;
> }
>
> // Reads the text of a formula as a person would, and knows nothing of the graph.
> class Formula {
>  public:
>   explicit Formula(const std::string& text) {
>     bool note = false;
>     for (const char c : text.substr(text.find('=') + 1)) {
>       note = c == '\n' ? false : note || c == '#';
>       if (!note && std::isspace(static_cast<unsigned char>(c)) == 0) text_ += c;
>     }
>   }
>   double at(Vec3 p) {
>     p_ = p;
>     i_ = 0;
>     const double v = sum();
>     EXPECT_EQ(i_, text_.size()) << text_.substr(i_, 40);
>     return v;
>   }
>
>  private:
>   char now() const { return i_ < text_.size() ? text_[i_] : '\0'; }
>   bool take(char c) { return now() == c ? (++i_, true) : false; }
>   bool word(const std::string& w) {
>     if (text_.compare(i_, w.size(), w) != 0) return false;
>     i_ += w.size();
>     return true;
>   }
>   double sum() {
>     double v = product();
>     for (;;) {
>       if (take('+')) {
>         v += product();
>       } else if (take('-')) {
>         v -= product();
>       } else {
>         return v;
>       }
>     }
>   }
>   double product() {
>     if (take('-')) return -product();
>     double v = power();
>     for (;;) {
>       if (take('*')) {
>         v *= power();
>       } else if (take('/')) {
>         v /= power();
>       } else {
>         return v;
>       }
>     }
>   }
>   double power() {
>     const double v = atom();
>     return take('^') ? std::pow(v, atom()) : v;
>   }
>   double atom() {
>     for (const bool least : {true, false}) {
>       if (!word(least ? "min(" : "max(")) continue;
>       double v = sum();
>       while (take(',')) v = least ? std::min(v, sum()) : std::max(v, sum());
>       EXPECT_TRUE(take(')'));
>       return v;
>     }
>     const bool root = word("sqrt");
>     const bool size = !root && word("abs");
>     if (take('(')) {
>       const double v = sum();
>       EXPECT_TRUE(take(')'));
>       return root ? std::sqrt(v) : size ? std::fabs(v) : v;
>     }
>     if (take('x')) return p_.x;
>     if (take('y')) return p_.y;
>     if (take('z')) return p_.z;
>     char* end = nullptr;
>     const double v = std::strtod(text_.c_str() + i_, &end);
>     EXPECT_NE(end, text_.c_str() + i_) << text_.substr(i_, 40);
>     if (end == text_.c_str() + i_) i_ = text_.size();
>     i_ = std::max(i_, static_cast<std::size_t>(end - text_.c_str()));
>     return v;
>   }
>
>   std::string text_;
>   Vec3 p_;
>   std::size_t i_ = 0;
> };
>
> TEST(ShapeFingerprint, AMovedOrTurnedPartKeepsIt) {
>   std::mt19937_64 rng(1);
>   std::size_t moves = 0;
>   for (const auto& [name, p] : parts()) {
>     const Fingerprint here = fingerprint(p.graph, p.root);
>     EXPECT_TRUE(here.complete) << name << ": " << here.missing;
>     EXPECT_EQ(here.code.rfind("FG1-FIELD-", 0), 0U) << here.code;
>     EXPECT_EQ(here.place, "");
>     for (int i = 0; i < 50; ++i) {
>       Graph g = p.graph;
>       const NodeId there = placed(g, p.root, any_place(rng));
>       const Fingerprint moved = fingerprint(g, there);
>       EXPECT_EQ(moved.code, here.code) << name;
>       EXPECT_EQ(moved.formula, here.formula) << name;
>       EXPECT_NE(moved.place, "") << name;
>       // With a union of one above it, the move is no longer at the root: it goes into the pieces.
>       const Fingerprint pieces = fingerprint(g, g.add(Kind::Union, {there}, {}));
>       EXPECT_EQ(pieces.code, here.code) << name;
>       moves += 2;
>     }
>   }
>   std::cout << "[ measured ] " << moves << " moves: the same code\n";
> }
>
> TEST(ShapeFingerprint, TheWayOfWritingDoesNotMatter) {
>   const auto code = [](bool other) {
>     Graph g;
>     const NodeId a = g.add(Kind::Box, {}, {40.0, 30.0, 12.0}, other ? "block" : "");
>     const Scalar size = other ? Scalar(g.add_param("hole", 10.0)) : Scalar(10.0);
>     const NodeId b = g.add(Kind::Transform, {g.add(Kind::Cylinder, {}, {size, Scalar(20.0)})},
>                            {Scalar(3.0), Scalar(4.0), Scalar(0.0)});
>     const NodeId c = g.add(Kind::Transform, {g.add(Kind::Sphere, {}, {6.0})}, {-9.0, 2.0, 6.0});
>     if (!other) return fingerprint(g, g.add(Kind::Difference, {a, b, c}, {})).code;
>     // The same, as "not (not a, or c, or b)".
>     const NodeId holes = g.add(Kind::Union, {c, b}, {});
>     const NodeId out = g.add(Kind::Union, {g.add(Kind::Complement, {a}, {}), holes}, {});
>     return fingerprint(g, g.add(Kind::Complement, {out}, {})).code;
>   };
>   EXPECT_EQ(code(false), code(true));
> }
>
> // Every number of every piece, 0.001 mm larger and smaller.
> TEST(ShapeFingerprint, EveryNumberCounts) {
>   std::size_t changes = 0;
>   for (const auto& [name, p] : parts()) {
>     const std::string code = fingerprint(p.graph, p.root).code;
>     for (const fg::graph::Node& n : p.graph.nodes()) {
>       if (n.kind == Kind::Scale || n.args.empty()) continue;
>       for (std::size_t i = 0; i < n.args.size(); ++i) {
>         // The axes of a frame and the direction of a plane are no lengths.
>         if ((n.kind == Kind::Transform && i > 2) || (n.kind == Kind::Plane && i < 3)) continue;
>         for (const double by : {kChange, -kChange}) {
>           fg::graph::Node other = n;
>           other.args[i] = p.graph.value(n.args[i]) + by;
>           const Graph g = p.graph.with_node(other);
>           EXPECT_NE(fingerprint(g, p.root).code, code)
>               << name << ": node " << n.id.v << " (" << fg::graph::kind_name(n.kind) << ") number "
>               << i;
>           ++changes;
>         }
>       }
>     }
>   }
>   std::cout << "[ measured ] " << changes << " changes of " << kChange << " mm\n";
>   EXPECT_GT(changes, 200U);
> }
>
> TEST(ShapeFingerprint, AMirroredPartHasAnotherOneUnlessItIsTheSamePart) {
>   // A block with a hole in its middle is its own mirror image. "everything" is not.
>   for (const std::string name : {"block_with_hole", "everything"}) {
>     const Part p = name == "everything" ? everything() : part_of(name);
>     Graph g = p.graph;
>     const NodeId m =
>         g.add(Kind::Transform, {p.root}, {0., 0., 0., -1., 0., 0., 0., 1., 0., 0., 0., 1.});
>     const NodeId mirrored = g.add(Kind::Union, {m}, {});  // so that it goes into the pieces
>     const bool same = fingerprint(g, mirrored).code == fingerprint(p.graph, p.root).code;
>     EXPECT_EQ(same, name != "everything") << name;
>   }
> }
>
> // The text alone against the engine: which side a point is on, also 0.001 mm from the surface, and
> // never a longer distance than the true one.
> TEST(ShapeFingerprint, TheFormulaHasTheSurfaceOfTheEngine) {
>   std::mt19937_64 rng(2);
>   std::size_t held = 0;
>   std::size_t close = 0;
>   for (const auto& [name, p] : parts()) {
>     const Fingerprint print = fingerprint(p.graph, p.root);
>     ASSERT_NE(print.formula, "") << name;
>     Formula formula(print.formula);
>     const fg::compile::Compiled built = fg::compile::compile(p.graph, p.root);
>     ASSERT_NE(built.program, nullptr) << name;
>     const double reach = name == "rc_chassis" ? 250.0 : 30.0;
>     const auto hold = [&](Vec3 q, std::size_t& count) {
>       const fg::eval::Sample s = fg::eval::evaluate(*built.program, q).sample;
>       if (std::fabs(s.value) <= s.error_bound + 1e-6 || s.status != fg::eval::Status::Certified) {
>         return s;
>       }
>       const double f = formula.at(q);
>       EXPECT_EQ(f < 0.0, s.value < 0.0) << name << " " << q.x << " " << q.y << " " << q.z;
>       EXPECT_LE(std::fabs(f), std::fabs(s.value) + s.error_bound + 1e-6) << name;
>       ++count;
>       return s;
>     };
>     for (int i = 0; i < 4000; ++i) {
>       const Vec3 q{reach * any(rng), reach * any(rng), 0.5 * reach * any(rng)};
>       const fg::eval::Sample s = hold(q, held);
>       const Vec3 foot = q - s.value * s.gradient;
>       for (const double off : {-kChange, kChange}) hold(foot + off * s.gradient, close);
>     }
>   }
>   std::cout << "[ measured ] the formula and the engine agree on the side of " << held
>             << " points, and of " << close << " next to the surface\n";
>   EXPECT_GT(held, 15'000U);
>   EXPECT_GT(close, 25'000U);
> }
>
> TEST(ShapeFingerprint, WhatHasNoFormulaSaysSo) {
>   Graph g;
>   const NodeId cone = g.add(Kind::Offset, {g.add(Kind::Cone, {}, {9.0, 3.0, 8.0})}, {1.0});
>   Fingerprint print = fingerprint(g, cone);
>   EXPECT_FALSE(print.complete);
>   EXPECT_EQ(print.code.rfind("FG1-FIELD-PART-", 0), 0U) << print.code;
>   EXPECT_NE(print.missing.find("cone"), std::string::npos) << print.missing;
>   EXPECT_EQ(print.formula, "");
>
>   print = fingerprint(g, g.add(Kind::Plane, {}, {0.0, 0.0, 1.0, 5.0}));
>   EXPECT_FALSE(print.complete);
>   EXPECT_EQ(print.formula, "f(x, y, z) =\n  z - 5\n");
>
>   // Each one uses the one before it twice: a thousand million pieces.
>   NodeId n = g.add(Kind::Sphere, {}, {1.0});
>   for (int i = 0; i < 30; ++i)
>     n = g.add(Kind::Union, {n, g.add(Kind::Transform, {n}, {1., 0., 0.})}, {});
>   print = fingerprint(g, n);
>   EXPECT_FALSE(print.complete);
>   EXPECT_EQ(print.code, "");
>   EXPECT_NE(print.missing.find("too many"), std::string::npos) << print.missing;
> }
>
> }  // namespace
> ```
<!-- context:end -->

## Connections
- [[Formula_1]] - `contains` [EXTRACTED]
- [[Part_4]] - `contains` [EXTRACTED]
- [[TEST()_15]] - `contains` [EXTRACTED]
- [[algorithm]] - `imports` [EXTRACTED]
- [[any()_1]] - `contains` [EXTRACTED]
- [[any_place()_2]] - `contains` [EXTRACTED]
- [[cctype]] - `imports` [EXTRACTED]
- [[cmath]] - `imports` [EXTRACTED]
- [[cstdlib]] - `imports` [EXTRACTED]
- [[evaluator.h]] - `imports` [EXTRACTED]
- [[everything()]] - `contains` [EXTRACTED]
- [[fstream]] - `imports` [EXTRACTED]
- [[graphfingerprint.h]] - `imports` [EXTRACTED]
- [[gtest]] - `imports` [EXTRACTED]
- [[iostream]] - `imports` [EXTRACTED]
- [[part_of()_1]] - `contains` [EXTRACTED]
- [[parts()]] - `contains` [EXTRACTED]
- [[placed()_1]] - `contains` [EXTRACTED]
- [[program.h]] - `imports` [EXTRACTED]
- [[random]] - `imports` [EXTRACTED]
- [[shape.h]] - `imports` [EXTRACTED]
- [[sstream]] - `imports` [EXTRACTED]
- [[string_115]] - `imports` [EXTRACTED]
- [[vector_124]] - `imports` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_225
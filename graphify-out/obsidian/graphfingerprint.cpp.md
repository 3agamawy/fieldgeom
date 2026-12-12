---
source_file: "src/graph/fingerprint.cpp"
type: "code"
community: "Community 131"
location: "L1"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_131
---

# graph/fingerprint.cpp

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

File [src/graph/fingerprint.cpp](vscode://file/C:/Users/3agamawy/fieldgeom/src/graph/fingerprint.cpp) · 476 lines

Recent commits:

- 2026-12-11 · `1777200ea` · Phase 1 up to Gate 1: steps 1 to 7, shapes in Python, viewer sizes, five planned steps
- 2026-12-07 · `70e0d8966` · The fingerprint of a design: one formula straight from the graph, and a code

Opening comment:

```cpp
// Sign convention: NEGATIVE inside (union = min). Units: millimetres.
```

> [!abstract]- Full source (476 lines)
> ```cpp
> // Sign convention: NEGATIVE inside (union = min). Units: millimetres.
> #include "fieldgeom/graph/fingerprint.h"
>
> #include <algorithm>
> #include <array>
> #include <charconv>
> #include <cmath>
> #include <utility>
> #include <vector>
>
> #include "fieldgeom/core/own_frame.h"
>
> namespace fg::graph {
> namespace {
>
> constexpr int kMaxDepth = 500;
> using Numbers = std::vector<std::int64_t>;
>
> // The graph as a tree, with every transform and scale carried down into the primitives.
> enum class Op : std::uint8_t { Leaf, Min, Max, Negate, Grow };
> struct Term {
>   Op op = Op::Leaf;
>   Kind kind = Kind::Union;
>   std::string name;
>   Frame3 at;                     // a leaf's own frame. A plane: a point on it, and its normal as z
>   std::array<double, 3> size{};  // radii and half lengths
>   double by = 0.0;               // Grow: the field minus this
>   ResourceId solid;
>   std::vector<Term> in;
> };
>
> Vec3 turned(const Frame3& f, Vec3 d) { return d.x * f.x + d.y * f.y + d.z * f.z; }
>
> Frame3 frame_of(const Graph& g, const Node& n) {
>   std::array<double, 12> v{0, 0, 0, 1, 0, 0, 0, 1, 0, 0, 0, 1};
>   for (std::size_t i = 0; i < std::min(n.args.size(), v.size()); ++i) v[i] = g.value(n.args[i]);
>   return {{v[0], v[1], v[2]}, {v[3], v[4], v[5]}, {v[6], v[7], v[8]}, {v[9], v[10], v[11]}};
> }
> Frame3 inside(const Frame3& outer, double scale, const Frame3& f) {
>   return {to_world(outer, scale * f.origin), turned(outer, f.x), turned(outer, f.y),
>           turned(outer, f.z)};
> }
>
> struct Builder {
>   const Graph& g;
>   std::size_t pieces = 0;
>   bool too_many = false;
>   std::size_t solids = 0;
>
>   Term build(NodeId id, const Frame3& at, double scale, int depth) {
>     Term t;
>     const Node* n = g.find(id);
>     if (n == nullptr || ++pieces > kMaxFingerprintPieces || depth > kMaxDepth) too_many = true;
>     if (too_many) return t;
>     t.kind = n->kind;
>     t.at = at;
>     std::array<double, 4> v{};
>     for (std::size_t i = 0; i < std::min(n->args.size(), v.size()); ++i) v[i] = g.value(n->args[i]);
>     const std::vector<NodeId> inputs = g.active_inputs(*n);
>     const auto all = [&](Op op) {
>       t.op = op;
>       for (const NodeId i : inputs) t.in.push_back(build(i, at, scale, depth + 1));
>     };
>     switch (n->kind) {
>       case Kind::Transform:
>         t = build(inputs[0], inside(at, scale, frame_of(g, *n)), scale, depth + 1);
>         break;
>       case Kind::Scale:
>         t = build(inputs[0], at, scale * v[0], depth + 1);
>         break;
>       case Kind::Union:
>         all(Op::Min);
>         break;
>       case Kind::Intersection:
>         all(Op::Max);
>         break;
>       case Kind::Difference:
>         all(Op::Max);
>         for (std::size_t i = 1; i < t.in.size(); ++i) {
>           Term out;
>           out.op = Op::Negate;
>           out.in.push_back(std::move(t.in[i]));
>           t.in[i] = std::move(out);
>         }
>         break;
>       case Kind::Complement:
>         all(Op::Negate);
>         break;
>       case Kind::Offset:
>         all(Op::Grow);
>         t.by = scale * v[0];
>         break;
>       case Kind::Plane: {
>         const Vec3 normal = turned(at, {v[0], v[1], v[2]});
>         t.at.z = normal / norm(normal);
>         t.at.origin = at.origin + (scale * v[3] / norm(normal)) * t.at.z;
>         break;
>       }
>       case Kind::FaceSet:
>         ++solids;
>         if (!n->resources.empty()) t.solid = n->resources[0];
>         t.size[0] = scale;
>         break;
>       default:
>         for (std::size_t i = 0; i < t.size.size(); ++i) t.size[i] = 0.5 * scale * v[i];
>     }
>     if (!n->name.empty()) t.name = n->name;
>     return t;
>   }
> };
>
> // The points that say where a leaf is and how it is turned. A leaf looks the same from all the
> // directions that leave them where they are, or change them with each other.
> void points_of(const Term& t, std::vector<Vec3>& out) {
>   const Frame3& f = t.at;
>   const auto pair = [&](Vec3 v) {
>     out.push_back(f.origin - v);
>     out.push_back(f.origin + v);
>   };
>   switch (t.kind) {
>     case Kind::Sphere:
>       out.push_back(f.origin);
>       break;
>     case Kind::Box:
>       pair(t.size[0] * f.x);
>       pair(t.size[1] * f.y);
>       pair(t.size[2] * f.z);
>       break;
>     case Kind::Cylinder:
>     case Kind::Capsule:
>       pair(t.size[1] * f.z);
>       break;
>     case Kind::Cone:
>       pair(t.size[2] * f.z);
>       break;
>     case Kind::Torus:
>       pair(t.size[0] * f.z);
>       break;
>     case Kind::FaceSet:
>       for (const Vec3 v : {Vec3{}, f.x, f.y, f.z}) out.push_back(f.origin + t.size[0] * v);
>       break;
>     default:
>       break;
>   }
> }
>
> std::int64_t steps(double v) { return std::llround(std::clamp(v / kFingerprintStep, -9e18, 9e18)); }
>
> // The tree as whole numbers of steps, seen from a frame. Complements and offsets are carried down
> // to the leaves, a union in a union is one union, and the order of the inputs does not matter.
> struct Counter {
>   double reach = 1.0;
>   const Frame3* frame = nullptr;
>
>   // `sign` times the field of `t`, minus `grow`.
>   Numbers count(const Term& t, int sign, double grow) const {
>     if (t.op == Op::Negate) return count(t.in[0], -sign, grow);
>     if (t.op == Op::Grow) return count(t.in[0], sign, grow + sign * t.by);
>     if (t.op == Op::Leaf) return leaf(t, sign, grow);
>     if (t.in.size() == 1) return count(t.in[0], sign, grow);
>     const bool least = (t.op == Op::Min) == (sign > 0);
>     std::vector<Numbers> parts;
>     gather(t, sign, grow, least, parts);
>     std::sort(parts.begin(), parts.end());
>     Numbers out{least ? -1 : -2, static_cast<std::int64_t>(parts.size())};
>     for (const Numbers& p : parts) {
>       out.push_back(static_cast<std::int64_t>(p.size()));
>       out.insert(out.end(), p.begin(), p.end());
>     }
>     return out;
>   }
>
>  private:
>   void gather(const Term& t, int sign, double grow, bool least, std::vector<Numbers>& to) const {
>     if (t.op == Op::Negate) return gather(t.in[0], -sign, grow, least, to);
>     if (t.op == Op::Grow) return gather(t.in[0], sign, grow + sign * t.by, least, to);
>     if (t.op != Op::Leaf && (t.in.size() == 1 || ((t.op == Op::Min) == (sign > 0)) == least)) {
>       for (const Term& i : t.in) gather(i, sign, grow, least, to);
>       return;
>     }
>     to.push_back(count(t, sign, grow));
>   }
>
>   Numbers leaf(const Term& t, int sign, double grow) const {
>     Numbers out{static_cast<std::int64_t>(t.kind), sign, steps(grow)};
>     if (t.kind == Kind::Plane) {
>       const Vec3 n = t.at.z;
>       for (const Vec3& axis : {frame->x, frame->y, frame->z})
>         out.push_back(steps(reach * dot(n, axis)));
>       out.push_back(steps(dot(n, t.at.origin - frame->origin)));
>       return out;
>     }
>     if (t.kind == Kind::FaceSet) {
>       for (const std::uint8_t b : t.solid.hash) out.push_back(b);
>     } else if (t.kind == Kind::Torus) {
>       out.push_back(steps(2.0 * t.size[1]));
>     } else if (t.kind != Kind::Box && t.kind != Kind::Cone) {
>       out.push_back(steps(2.0 * t.size[0]));
>     }
>     std::vector<Vec3> points;
>     points_of(t, points);
>     std::vector<std::array<std::int64_t, 4>> seen;
>     for (std::size_t i = 0; i < points.size(); ++i) {
>       const Vec3 p = to_local(*frame, points[i]);
>       // Each end of a cone has a size of its own.
>       seen.push_back(
>           {steps(p.x), steps(p.y), steps(p.z), t.kind == Kind::Cone ? steps(2.0 * t.size[i]) : 0});
>     }
>     if (t.kind != Kind::FaceSet) std::sort(seen.begin(), seen.end());
>     for (const auto& p : seen) out.insert(out.end(), p.begin(), p.end());
>     return out;
>   }
> };
>
> void collect(const Term& t, OwnVectors& own, std::vector<Vec3>& points, double& radius) {
>   for (const Term& i : t.in) collect(i, own, points, radius);
>   if (t.op != Op::Leaf) return;
>   if (t.kind == Kind::Plane) {
>     own.pointers.push_back({1, t.at.z});
>   } else {
>     radius = std::max({radius, t.size[0], t.size[1], t.size[2]});
>   }
>   points_of(t, points);
>   for (const Vec3& v : {t.at.z, t.at.x, t.at.y}) own.spare.push_back(v);
> }
>
> // ------------------------------------------------------------------------------- the formula
>
> // With as many digits as `per` has zeros.
> std::string number(double v, double per = 1e9) {
>   const double r = std::fabs(v) < 1e6 ? std::round(v * per) / per : v;
>   char buffer[40];
>   const auto end = std::to_chars(buffer, buffer + sizeof buffer, r == 0.0 ? 0.0 : r).ptr;
>   return std::string(buffer, end);
> }
> // " - 8", " + 8", or nothing for a 0.
> std::string plus(double v) {
>   const std::string n = number(std::fabs(v));
>   return n == "0" ? std::string() : (v < 0.0 ? " - " : " + ") + n;
> }
>
> // The distance along `d` from `from`: "x - 4", or "0.6*x + 0.8*z - 2". `even`: only its size
> // counts.
> std::string along(Vec3 d, Vec3 from, bool even) {
>   constexpr double kTiny = 1e-12;
>   const std::array<double, 3> c{d.x, d.y, d.z};
>   if (even) {
>     for (const double v : c) {
>       if (std::fabs(v) <= kTiny) continue;
>       if (v < 0.0) return along(-d, from, false);
>       break;
>     }
>   }
>   std::string out;
>   for (std::size_t i = 0; i < 3; ++i) {
>     if (std::fabs(c[i]) <= kTiny) continue;
>     out += out.empty() ? (c[i] < 0.0 ? "-" : "") : (c[i] < 0.0 ? " - " : " + ");
>     const std::string n = number(std::fabs(c[i]), 1e12);
>     if (n != "1") out += n + "*";
>     out += "xyz"[i];
>   }
>   return out + plus(-dot(d, from));
> }
> std::string squared(const std::string& s) { return (s.size() == 1 ? s : "(" + s + ")") + "^2"; }
>
> // One direction for d and for -d: the first coordinate that is not zero is positive.
> bool turned_round(Vec3 d) {
>   for (const double v : {d.x, d.y, d.z}) {
>     if (std::fabs(v) <= 1e-12) continue;
>     return v < 0.0;
>   }
>   return false;
> }
> Vec3 either_way(Vec3 d) { return turned_round(d) ? -d : d; }
> // An order of directions that does not depend on which of them a leaf calls its x: by the x
> // coordinate, then y, then z, the larger first. The three axes come out as x, y, z.
> bool comes_before(Vec3 a, Vec3 b) {
>   a = either_way(a);
>   b = either_way(b);
>   const std::array<double, 3> by{a.x - b.x, a.y - b.y, a.z - b.z};
>   for (const double v : by) {
>     if (std::fabs(v) > 1e-9) return v > 0.0;
>   }
>   return false;
> }
>
> // How far from the axis of a round leaf. The two directions across the axis are taken from the
> // axis alone, and are the same for an axis and for its opposite. Never the leaf's own x and y: a
> // round leaf has no angle to count from, and its text must not hold one (step #4).
> std::string from_axis(const Frame3& f) {
>   const Vec3 z = either_way(f.z);
>   Vec3 a = any_perpendicular(z);
>   Vec3 b = cross(z, a);
>   const std::array<Vec3, 3> axes{Vec3{1, 0, 0}, Vec3{0, 1, 0}, Vec3{0, 0, 1}};
>   for (std::size_t i = 0; i < 3; ++i) {
>     if (norm(cross(f.z, axes[i])) > 1e-12) continue;
>     a = axes[i == 0 ? 1 : 0];
>     b = axes[i == 2 ? 1 : 2];
>   }
>   return "sqrt(" + squared(along(a, f.origin, true)) + " + " + squared(along(b, f.origin, true)) +
>          ")";
> }
>
> // The largest of them. `exact`: the distance to the corner where more than one is above 0.
> std::string most(const std::vector<std::string>& of, bool exact) {
>   std::string list;
>   std::string corner;
>   for (const std::string& s : of) {
>     list += (list.empty() ? "" : ", ") + s;
>     corner += (corner.empty() ? "" : " + ") + ("max(" + s + ", 0)^2");
>   }
>   if (!exact) return "max(" + list + ")";
>   return "sqrt(" + corner + ") + min(max(" + list + "), 0)";
> }
>
> struct Writer {
>   std::string out;
>   bool no_cone = false;  // a cone that is grown: its rounded corners have no short formula
>
>   // A leaf or an offset is a sum: it needs brackets behind a minus.
>   static bool is_sum(const Term& t, bool exact) {
>     if (t.op == Op::Grow) return true;
>     if (t.op != Op::Leaf) return false;
>     return exact || !(t.kind == Kind::Box || t.kind == Kind::Cylinder || t.kind == Kind::Cone);
>   }
>
>   std::string leaf(const Term& t, bool exact) {
>     const Frame3& f = t.at;
>     const auto& s = t.size;
>     const auto beyond = [&](Vec3 d, double half) {
>       return "abs(" + along(d, f.origin, true) + ")" + plus(-half);
>     };
>     switch (t.kind) {
>       case Kind::Plane:
>         return along(f.z, f.origin, false);
>       case Kind::Sphere:
>         return "sqrt(" + squared(along({1, 0, 0}, f.origin, true)) + " + " +
>                squared(along({0, 1, 0}, f.origin, true)) + " + " +
>                squared(along({0, 0, 1}, f.origin, true)) + ")" + plus(-s[0]);
>       case Kind::Box: {
>         // The sides in an order of their own: a box turned a quarter, with two of its sizes
>         // changed over, is the same box and gets the same text (step #4).
>         std::array<std::pair<Vec3, double>, 3> sides{std::pair{f.x, s[0]}, std::pair{f.y, s[1]},
>                                                      std::pair{f.z, s[2]}};
>         std::stable_sort(sides.begin(), sides.end(), [](const auto& a, const auto& b) {
>           return comes_before(a.first, b.first);
>         });
>         return most(
>             {beyond(sides[0].first, sides[0].second), beyond(sides[1].first, sides[1].second),
>              beyond(sides[2].first, sides[2].second)},
>             exact);
>       }
>       case Kind::Cylinder:
>         return most({from_axis(f) + plus(-s[0]), beyond(f.z, s[1])}, exact);
>       case Kind::Capsule:
>         return "sqrt(" + squared(from_axis(f)) + " + max(" + beyond(f.z, s[1]) + ", 0)^2)" +
>                plus(-s[0]);
>       case Kind::Cone: {
>         no_cone = no_cone || exact;
>         // A cone can be written from either end. The text counts along one direction of the
>         // axis, whichever end the leaf starts from (step #4).
>         const bool round = turned_round(f.z);
>         const double k = (round ? -0.5 : 0.5) * (s[1] - s[0]) / s[2];
>         const std::string slope = number(std::fabs(k), 1e12);
>         const std::string side =
>             "(" + from_axis(f) + (k > 0.0 ? " - " : " + ") + (slope == "1" ? "(" : slope + "*(") +
>             along(round ? -f.z : f.z, f.origin, false) + ")" + plus(-0.5 * (s[0] + s[1])) + ")/" +
>             number(std::sqrt(1.0 + k * k), 1e12);
>         return most({side, beyond(f.z, s[2])}, false);
>       }
>       case Kind::Torus:
>         return "sqrt((" + from_axis(f) + plus(-s[0]) + ")^2 + " +
>                squared(along(f.z, f.origin, true)) + ")" + plus(-s[1]);
>       default:
>         return "0";
>     }
>   }
>
>   static std::string comment(const std::string& name) {
>     if (name.empty()) return "\n";
>     std::string clean = name;
>     for (char& c : clean) c = static_cast<unsigned char>(c) < 0x20 ? ' ' : c;
>     return "  # " + clean + "\n";
>   }
>
>   // `exact`: an offset above needs the true distance, not only the side.
>   void write(const Term& t, const std::string& before, const std::string& after, std::size_t indent,
>              const std::string& outer_name, bool exact) {
>     const std::string& name = outer_name.empty() ? t.name : outer_name;
>     const Term* in = t.in.empty() ? nullptr : &t.in[0];
>     if ((t.op == Op::Min || t.op == Op::Max) && t.in.size() == 1) {
>       // Looked through, with what is behind a minus kept in brackets.
>       return write(*in, before + "(", ")" + after, indent, name, exact);
>     }
>     if (t.op == Op::Negate) {
>       if (in->op == Op::Negate) return write(in->in[0], before, after, indent, name, exact);
>       const bool sum = is_sum(*in, exact);
>       return write(*in, before + (sum ? "-(" : "-"), (sum ? ")" : "") + after, indent, name, exact);
>     }
>     if (t.op == Op::Grow) return write(*in, before, plus(-t.by) + after, indent, name, true);
>     if (t.op == Op::Leaf) {
>       out += std::string(indent, ' ') + before + leaf(t, exact) + after + comment(name);
>       return;
>     }
>     out += std::string(indent, ' ') + before + (t.op == Op::Min ? "min(" : "max(") + comment(name);
>     for (std::size_t i = 0; i < t.in.size(); ++i) {
>       write(t.in[i], "", i + 1 < t.in.size() ? "," : "", indent + 2, "", exact);
>     }
>     out += std::string(indent, ' ') + ")" + after + "\n";
>   }
> };
>
> std::string place_text(const Frame3& f) {
>   const auto vec = [](Vec3 v) {
>     return "(" + number(v.x) + ", " + number(v.y) + ", " + number(v.z) + ")";
>   };
>   std::string out;
>   if (norm(f.x - Vec3{1, 0, 0}) + norm(f.y - Vec3{0, 1, 0}) + norm(f.z - Vec3{0, 0, 1}) > 1e-12) {
>     out = "turned, with its axes along " + vec(f.x) + ", " + vec(f.y) + " and " + vec(f.z);
>   }
>   if (norm(f.origin) > 1e-9)
>     out += (out.empty() ? "moved by " : ", then moved by ") + vec(f.origin);
>   return out;
> }
>
> }  // namespace
>
> Fingerprint fingerprint(const Graph& graph, NodeId root) {
>   Fingerprint out;
>   Frame3 place;
>   for (int i = 0; i < kMaxDepth; ++i) {
>     const Node* n = graph.find(root);
>     if (n == nullptr || n->kind != Kind::Transform) break;
>     place = inside(place, 1.0, frame_of(graph, *n));
>     root = graph.active_inputs(*n)[0];
>   }
>   out.place = place_text(place);
>
>   Builder builder{graph};
>   const Term tree = builder.build(root, Frame3{}, 1.0, 0);
>   if (builder.too_many) {
>     out.missing = "it has too many pieces for a fingerprint";
>     return out;
>   }
>   OwnVectors own;
>   std::vector<Vec3> points;
>   double radius = 0.0;
>   collect(tree, own, points, radius);
>   set_origin(own, points, radius);
>   Counter counter{own.reach};
>   const auto numbers = [&](const Frame3& f) {
>     counter.frame = &f;
>     return counter.count(tree, 1, 0.0);
>   };
>   const Frame3 frame = own_frame(own, [&](const Frame3& f) {
>     std::uint64_t h = 1;
>     for (const std::int64_t v : numbers(f)) h = mixed(h, static_cast<std::uint64_t>(v));
>     return h;
>   });
>
>   Writer writer;
>   writer.write(tree, "", "", 2, "", false);
>   if (builder.solids > 0) {
>     out.missing = "an imported solid has no formula here";
>   } else if (writer.no_cone) {
>     out.missing = "a cone that is grown or shrunk has no formula yet";
>   } else {
>     out.formula = "f(x, y, z) =\n" + writer.out;
>     if (points.empty()) out.missing = "it has only planes, so nothing says where it is";
>   }
>   out.complete = out.missing.empty();
>   out.code = fingerprint_code(out.complete ? "FG1-FIELD" : "FG1-FIELD-PART", numbers(frame));
>   return out;
> }
>
> }  // namespace fg::graph
> ```
<!-- context:end -->

## Connections
- [[Array_15]] - `imports` [EXTRACTED]
- [[Builder_3]] - `contains` [EXTRACTED]
- [[Counter_1]] - `contains` [EXTRACTED]
- [[Fingerprint_3]] - `imports` [EXTRACTED]
- [[Numbers_2]] - `contains` [EXTRACTED]
- [[Op]] - `contains` [EXTRACTED]
- [[Term]] - `contains` [EXTRACTED]
- [[Writer]] - `contains` [EXTRACTED]
- [[algorithm]] - `imports` [EXTRACTED]
- [[along()]] - `contains` [EXTRACTED]
- [[charconv]] - `imports` [EXTRACTED]
- [[cmath]] - `imports` [EXTRACTED]
- [[collect()_1]] - `contains` [EXTRACTED]
- [[comes_before()]] - `contains` [EXTRACTED]
- [[either_way()]] - `contains` [EXTRACTED]
- [[fingerprint()_1]] - `contains` [EXTRACTED]
- [[frame_of()_1]] - `contains` [EXTRACTED]
- [[from_axis()]] - `contains` [EXTRACTED]
- [[inside()_2]] - `contains` [EXTRACTED]
- [[most()_1]] - `contains` [EXTRACTED]
- [[number()_4]] - `contains` [EXTRACTED]
- [[own_frame.h]] - `imports` [EXTRACTED]
- [[place_text()]] - `contains` [EXTRACTED]
- [[plus()]] - `contains` [EXTRACTED]
- [[points_of()]] - `contains` [EXTRACTED]
- [[squared()]] - `contains` [EXTRACTED]
- [[steps()_1]] - `contains` [EXTRACTED]
- [[turned()_1]] - `contains` [EXTRACTED]
- [[turned_round()]] - `contains` [EXTRACTED]
- [[utility]] - `imports` [EXTRACTED]
- [[vector_167]] - `imports` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_131
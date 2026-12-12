---
source_file: "src/compile/formula.cpp"
type: "code"
community: "Community 342"
location: "L1"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_342
---

# formula.cpp

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

File [src/compile/formula.cpp](vscode://file/C:/Users/3agamawy/fieldgeom/src/compile/formula.cpp) · 541 lines

Recent commits:

- 2026-12-08 · `3dae35261` · Exact distances at edges from a design's formula, and a map of which shapes matter where
- 2026-12-07 · `6a9ea8b64` · The formula of a design runs on the GPU, many designs at once

Opening comment:

```cpp
// Sign convention: NEGATIVE inside (union = min). Units: millimetres.
```

> [!abstract]- Full source (541 lines)
> ```cpp
> // Sign convention: NEGATIVE inside (union = min). Units: millimetres.
> #include "fieldgeom/compile/formula.h"
>
> #include <algorithm>
> #include <cmath>
> #include <utility>
>
> namespace fg::compile {
> namespace {
>
> namespace f = prim::formula;
>
> constexpr double kU = 0x1.0p-24;  // float32 rounds by at most this share
>
> // How far off the float32 value of each shape can be, in roundings of (|q| + size): the steps of
> // f::distance() counted one by one, and one more for each size.
> constexpr double kRoundings[8] = {6, 6, 8, 9, 8, 22, 10, 22};
>
> constexpr std::size_t kMostSteps = 4096;
> constexpr int kMostLevels = 500;
>
> using Shape = Formula::Shape;
> Shape shape_of(const Leaf& leaf) {
>   Shape s;
>   double scale = 1.0;
>   if (!leaf.place.identity) {
>     const IAffine& a = leaf.place.to_local;
>     scale = leaf.place.stretch.mid();
>     const double c[3] = {a.c.x.mid(), a.c.y.mid(), a.c.z.mid()};
>     for (int i = 0; i < 3; ++i) {
>       for (int j = 0; j < 3; ++j) {
>         s.turn[i][j] = a.m[i][j].mid() * scale;
>         s.at[j] -= s.turn[i][j] * c[i] * scale;
>       }
>     }
>   }
>   s.kind = static_cast<std::uint32_t>(leaf.kind);
>   std::copy_n(leaf.params.begin(), 4, s.k);
>   if (leaf.kind == LeafKind::Plane) {
>     const double n = std::sqrt(s.k[0] * s.k[0] + s.k[1] * s.k[1] + s.k[2] * s.k[2]);
>     for (int i = 0; i < 3; ++i) s.k[i] /= n;
>     s.k[3] *= scale / n;
>   } else {
>     for (double& x : s.k) x *= scale;
>   }
>   return s;
> }
>
> f::Step step_of(const Shape& s, const double* centre) {
>   f::Step out{};
>   bool straight = true;  // the axes are world axes, maybe in another order
>   out.upright = 1;
>   for (int i = 0; i < 3; ++i) {
>     for (int j = 0; j < 3; ++j) {
>       const float t = out.turn[4 * i + j] = static_cast<float>(s.turn[i][j]);
>       straight = straight && (t == 0.0F || t == 1.0F || t == -1.0F);
>       if (t != (i == j ? 1.0F : 0.0F)) out.upright = 0;
>     }
>     out.at[i] = static_cast<float>(s.at[i] - centre[i]);
>     out.rest[i] = static_cast<float>(s.at[i] - centre[i] - static_cast<double>(out.at[i]));
>   }
>   double size = 0.0;
>   for (int i = 0; i < 4; ++i) {
>     out.k[i] = static_cast<float>(s.k[i]);
>     size += s.kind == 0 && i < 3 ? 0.0 : std::fabs(s.k[i]);
>   }
>   out.round = static_cast<float>(s.round);
>   size += s.round;
>   out.shape = static_cast<std::uint16_t>(s.kind);
>   out.size = static_cast<float>(size * (1.0 + 1e-6));
>   // Bringing the point into the shape's frame rounds too, and so does putting the two ends on.
>   out.off = static_cast<float>(1.25 * kU * (kRoundings[s.kind] + (straight ? 3.0 : 10.0)));
>   return out;
> }
>
> struct Group {  // shapes that are joined, or cut away, by one operation
>   std::uint32_t leaf = 0;
>   Shape shape;
>   bool used = false;
> };
>
> // Boxes and cylinders that make a plate with rounded corners together: two crossed boxes with four
> // cylinders, or one box with two (a slot). Then plates that make one with a round edge: the whole
> // outline, a smaller plate that goes deeper, and the cylinders, rings or balls between them.
> class Plates {
>  public:
>   struct Plate {
>     Shape shape;
>     std::vector<Formula::From> faces;
>   };
>   explicit Plates(std::vector<Group>& group) : group_(group) {}
>
>   // What is in a plate is marked as used.
>   std::vector<Plate> find() {
>     std::vector<Plate> found;
>     for (std::size_t i = 0; i < group_.size(); ++i) {
>       for (int up = 0; up < 3 && is(i, 2); ++up) {
>         for (std::size_t j = i + 1; j <= group_.size() && is(i, 2); ++j) {
>           Plate p{{}, std::vector<Formula::From>(18)};
>           if (j < group_.size() ? crossed(i, j, up, p) : slot(i, up, p)) {
>             found.push_back(std::move(p));
>           }
>         }
>       }
>     }
>     for (Plate& p : found) {
>       if (p.shape.round == 0.0) deepen(p, found);
>     }
>     std::erase_if(found, [](const Plate& p) { return p.faces.empty(); });
>     for (std::size_t i = 0; i < group_.size(); ++i) {  // a round one
>       if (is(i, 3)) {
>         Plate p{group_[i].shape, std::vector<Formula::From>(18)};
>         p.shape.kind = f::kPlate;
>         p.shape.k[2] = p.shape.k[1];
>         p.shape.k[3] = p.shape.k[0];
>         p.shape.k[0] = p.shape.k[1] = 0.0;
>         for (std::uint32_t k = 0; k < 10; ++k) p.faces[k] = {group_[i].leaf, k < 2 ? k + 1 : 0};
>         group_[i].used = true;
>         if (deepen(p, found)) {
>           found.push_back(std::move(p));
>         } else {
>           group_[i].used = false;
>         }
>       }
>     }
>     return found;
>   }
>
>  private:
>   static constexpr double kSame = 1e-9;
>
>   bool is(std::size_t i, std::uint32_t kind) const {
>     return !group_[i].used && group_[i].shape.kind == kind;
>   }
>   // The box's frame with axis `up` as z. axis[i]: which axis of the box is axis i of the plate.
>   static Shape turned(const Shape& b, int up, int* axis) {
>     Shape s = b;
>     for (int i = 0; i < 3; ++i) {
>       axis[i] = (up + 1 + i) % 3;
>       std::copy_n(b.turn[axis[i]], 3, s.turn[i]);
>       s.k[i] = b.k[axis[i]];
>     }
>     s.kind = f::kPlate;
>     return s;
>   }
>   static double size_of(const Shape& s) {
>     return std::fabs(s.k[0]) + std::fabs(s.k[1]) + std::fabs(s.k[2]) + std::fabs(s.k[3]);
>   }
>   static double along(const Shape& a, int i, const Shape& b, int j) {
>     return a.turn[i][0] * b.turn[j][0] + a.turn[i][1] * b.turn[j][1] + a.turn[i][2] * b.turn[j][2];
>   }
>   // Where the origin of s is in the frame of `in`, against (x, y, z).
>   static bool at(const Shape& in, const Shape& s, double x, double y, double z, double size) {
>     for (int j = 0; j < 3; ++j) {
>       const double want = in.at[j] + x * in.turn[0][j] + y * in.turn[1][j] + z * in.turn[2][j];
>       if (std::fabs(s.at[j] - want) > kSame * size) return false;
>     }
>     return true;
>   }
>   // A shape that is not used yet, at (x, y, z) in the frame of `in`, whose own z goes along axis
>   // `axis` of it, with these sizes.
>   std::size_t find_one(const Shape& in, std::uint32_t kind, double x, double y, double z, int axis,
>                        double k0, double k1) const {
>     const double size = size_of(in) + k0 + k1;
>     for (std::size_t i = 0; i < group_.size(); ++i) {
>       const Shape& c = group_[i].shape;
>       if (is(i, kind) && std::fabs(c.k[0] - k0) <= kSame * size &&
>           (kind == 1 || std::fabs(c.k[1] - k1) <= kSame * size) && at(in, c, x, y, z, size) &&
>           (kind == 1 || std::fabs(along(c, 2, in, axis)) >= 1.0 - 1e-15)) {
>         return i;
>       }
>     }
>     return group_.size();
>   }
>   // Finds the same thing at all corners, in the order -x-y, +x-y, -x+y, +x+y.
>   bool corners(const Shape& plate, std::uint32_t kind, double z, double k0, double k1,
>                std::size_t* found) const {
>     for (int i = 0; i < 4; ++i) {
>       found[i] = find_one(plate, kind, (i & 1) != 0 ? plate.k[0] : -plate.k[0],
>                           (i & 2) != 0 ? plate.k[1] : -plate.k[1], z, 2, k0, k1);
>       if (found[i] == group_.size()) return false;
>     }
>     return true;
>   }
>   void use(const std::size_t* found, std::size_t first_face, Plate& p) {
>     for (std::size_t i = 0; i < 4; ++i) {
>       group_[found[i]].used = true;
>       p.faces[first_face + i] = {group_[found[i]].leaf, 0};
>     }
>   }
>   static std::uint32_t face(const int* axis, int i, int high) {
>     return static_cast<std::uint32_t>(2 * axis[i] + high);
>   }
>
>   bool crossed(std::size_t i, std::size_t j, int up, Plate& p) {
>     if (!is(j, 2)) return false;
>     int axis[3];
>     const Shape a = turned(group_[i].shape, up, axis);
>     const Shape b = turned(group_[j].shape, up, axis);
>     const double size = size_of(a);
>     if (!at(a, b, 0.0, 0.0, 0.0, size) || !same_turn(a, b)) return false;
>     const bool first = a.k[0] > b.k[0];  // is the one that is long in x
>     const Shape& wide = first ? a : b;
>     const Shape& deep = first ? b : a;
>     const double r = wide.k[0] - deep.k[0];
>     if (r <= kSame * size || std::fabs(deep.k[1] - wide.k[1] - r) > kSame * size ||
>         std::fabs(a.k[2] - b.k[2]) > kSame * size) {
>       return false;
>     }
>     p.shape = a;
>     p.shape.k[0] = deep.k[0];
>     p.shape.k[1] = wide.k[1];
>     p.shape.k[3] = r;
>     std::size_t found[4];
>     if (!corners(p.shape, 3, 0.0, r, a.k[2], found)) return false;
>     use(found, 6, p);
>     const std::uint32_t w = group_[first ? i : j].leaf;
>     const std::uint32_t d = group_[first ? j : i].leaf;
>     for (int high = 0; high < 2; ++high) {
>       const auto h = static_cast<std::size_t>(high);
>       p.faces[h] = {w, face(axis, 2, high)};
>       p.faces[2 + h] = {w, face(axis, 0, high)};
>       p.faces[4 + h] = {d, face(axis, 1, high)};
>     }
>     group_[i].used = group_[j].used = true;
>     return true;
>   }
>
>   bool slot(std::size_t i, int up, Plate& p) {
>     int axis[3];
>     const Shape b = turned(group_[i].shape, up, axis);
>     for (const int across : {1, 0}) {
>       p.shape = b;
>       p.shape.k[across] = 0.0;
>       p.shape.k[3] = b.k[across];
>       std::size_t found[4];
>       if (!corners(p.shape, 3, 0.0, b.k[across], b.k[2], found)) continue;
>       use(found, 6, p);
>       for (int high = 0; high < 2; ++high) {
>         const auto h = static_cast<std::size_t>(high);
>         const std::uint32_t leaf = group_[i].leaf;
>         p.faces[h] = {leaf, face(axis, 2, high)};
>         p.faces[2 + h] = {leaf, face(axis, 0, high)};
>         p.faces[4 + h] = {leaf, face(axis, 1, high)};
>       }
>       group_[i].used = true;
>       return true;
>     }
>     return false;
>   }
>   static bool same_turn(const Shape& a, const Shape& b) {
>     for (int r = 0; r < 3; ++r) {
>       if (along(a, r, b, r) < 1.0 - 1e-15) return false;
>     }
>     return true;
>   }
>
>   // Makes `p` deeper, with a round edge, if the smaller plate and what is between them are there.
>   bool deepen(Plate& p, std::vector<Plate>& plates) {
>     for (Plate& inner : plates) {
>       const Shape& in = inner.shape;
>       if (&inner != &p && !inner.faces.empty() && in.round == 0.0 && same_turn(p.shape, in) &&
>           same(p.shape.k[0], in.k[0], p.shape) && same(p.shape.k[1], in.k[1], p.shape) &&
>           rounded(p, in, in.k[3], inner.faces[0], inner.faces[1])) {
>         inner.faces.clear();
>         return true;
>       }
>     }
>     for (std::size_t i = 0; i < group_.size(); ++i) {
>       const Shape& s = group_[i].shape;
>       if (is(i, 2)) {  // edge and corners have the same radius
>         for (int up = 0; up < 3; ++up) {
>           int axis[3];
>           const Shape in = turned(s, up, axis);
>           const std::uint32_t leaf = group_[i].leaf;
>           if (same_turn(p.shape, in) && same(p.shape.k[0], in.k[0], p.shape) &&
>               same(p.shape.k[1], in.k[1], p.shape) &&
>               rounded(p, in, 0.0, {leaf, face(axis, 2, 0)}, {leaf, face(axis, 2, 1)})) {
>             group_[i].used = true;
>             return true;
>           }
>         }
>       } else if (is(i, 3) && p.shape.k[0] == 0.0 && p.shape.k[1] == 0.0 &&
>                  std::fabs(along(p.shape, 2, s, 2)) >= 1.0 - 1e-15) {
>         Shape in = p.shape;
>         std::copy_n(s.at, 3, in.at);
>         in.k[2] = s.k[1];
>         const bool along_z = along(p.shape, 2, s, 2) > 0.0;
>         const std::uint32_t leaf = group_[i].leaf;
>         if (rounded(p, in, s.k[0], {leaf, along_z ? 1U : 2U}, {leaf, along_z ? 2U : 1U})) {
>           group_[i].used = true;
>           return true;
>         }
>       }
>     }
>     return false;
>   }
>   static bool same(double a, double b, const Shape& in) {
>     return std::fabs(a - b) <= kSame * size_of(in);
>   }
>   // `in`: the deeper plate, with corners of radius r. `low` and `high`: the faces at its ends.
>   bool rounded(Plate& p, const Shape& in, double r, Formula::From low, Formula::From high) {
>     const Shape& s = p.shape;
>     const double size = size_of(s);
>     const double e = s.k[3] - r;
>     if (e <= kSame * size || s.k[2] * 2.0 < e ||
>         std::fabs(in.k[2] - s.k[2] - 0.5 * e) > kSame * size) {
>       return false;
>     }
>     const bool down = at(s, in, 0.0, 0.0, -0.5 * e, size);
>     if (!down && !at(s, in, 0.0, 0.0, 0.5 * e, size)) return false;
>     const double z = down ? -s.k[2] : s.k[2];
>     std::size_t corner[4];
>     if (r > kSame * size ? !corners(s, 6, z, r, e, corner) : !corners(s, 1, z, e, 0.0, corner)) {
>       return false;
>     }
>     std::size_t side[4] = {corner[0], corner[0], corner[0], corner[0]};
>     for (int i = 0; i < 4; ++i) {  // -x +x -y +y
>       const int along_axis = i < 2 ? 1 : 0;
>       const double half = s.k[along_axis];
>       const double out = ((i & 1) != 0 ? 1.0 : -1.0) * (s.k[1 - along_axis] + r);
>       if (half <= kSame * size) continue;
>       side[i] = find_one(s, 3, i < 2 ? out : 0.0, i < 2 ? 0.0 : out, z, along_axis, e, half);
>       if (side[i] == group_.size()) return false;
>     }
>     use(side, 10, p);
>     use(corner, 14, p);
>     p.faces[0] = down ? low : high;
>     p.shape.round = e;
>     std::copy_n(in.at, 3, p.shape.at);
>     p.shape.k[2] = in.k[2];
>     if (!down) {  // the round edge is at the low end: turn it over, about its x
>       p.faces[1] = low;
>       for (int j = 0; j < 3; ++j) {
>         p.shape.turn[1][j] = -p.shape.turn[1][j];
>         p.shape.turn[2][j] = -p.shape.turn[2][j];
>       }
>       std::swap(p.faces[4], p.faces[5]);
>       std::swap(p.faces[12], p.faces[13]);
>       for (const std::size_t c : {6U, 7U, 14U, 15U}) std::swap(p.faces[c], p.faces[c + 2]);
>     }
>     return true;
>   }
>
>   std::vector<Group>& group_;
> };
>
> class Maker {
>  public:
>   Maker(const Program& program, Formula& out, std::string& why)
>       : program_(program), out_(out), why_(why) {
>     const Box3& b = program.bounds;
>     bounded_ = std::isfinite(norm(b.hi - b.lo));
>     for (const Instr& in : program.tape) bounded_ = bounded_ && in.op != Op::Offset;
>   }
>
>   // Puts the steps of instruction `i` on the list, its negative with `flip`. `waiting`: how many
>   // values wait below it.
>   bool add(std::uint32_t i, bool flip, int waiting, int level) {
>     if (waiting >= f::kDepth || level > kMostLevels || out_.steps.size() > kMostSteps) {
>       why_ = out_.steps.size() > kMostSteps ? "it has too many shapes" : "it is nested too deeply";
>       return false;
>     }
>     while (program_.tape[i].op == Op::Neg) {
>       i = program_.tape[i].a;
>       flip = !flip;
>     }
>     const Instr& in = program_.tape[i];
>     switch (in.op) {
>       case Op::Leaf: {
>         leaf(shape_of(program_.leaves[in.a]), in.a, flip, f::kLoad);
>         return true;
>       }
>       case Op::Offset: {
>         if (!add(in.a, flip, waiting, level + 1)) return false;
>         f::Step s{};
>         s.op = f::kOffset;
>         s.upright = 1;
>         s.k[0] = static_cast<float>(flip ? -in.c.mid() : in.c.mid());
>         s.k[1] = static_cast<float>(in.c.rad() + 2.0 * kU * std::fabs(in.c.mid()));
>         put(s);
>         return true;
>       }
>       case Op::Min:
>       case Op::Max:
>         return join(i, flip, waiting, level);
>       default:
>         why_ = "it has a step that is not known here";
>         return false;
>     }
>   }
>
>  private:
>   void put(const f::Step& s, const Shape& shape = {}, std::uint32_t from = 0) {
>     out_.steps.push_back(s);
>     out_.shapes.push_back(shape);
>     out_.from.push_back(from);
>   }
>   void leaf(const Shape& s, std::uint32_t from, bool flip, f::Op op) {
>     f::Step step = step_of(s, out_.centre);
>     step.open = flip && bounded_ ? open_faces(s) : 0;
>     step.flip = flip ? 1 : 0;
>     step.op = op;
>     put(step, s, from);
>   }
>
>   // The flat faces of a cut that the whole part is on the inner side of. Cutting on beyond them
>   // takes nothing more away, and their distance would only be in the way.
>   std::uint32_t open_faces(const Shape& s) const {
>     const int first = s.kind == 2 ? 0 : 2;  // axis
>     const int low = s.kind == 2 ? 0 : (s.kind == 3 ? 1 : 0);
>     if (s.kind == 5) return open_cone(s);
>     if (s.kind != 2 && s.kind != 3 && s.kind != f::kPlate) return 0;
>     std::uint32_t open = 0;
>     const Vec3 half = 0.5 * (program_.bounds.hi - program_.bounds.lo);
>     for (int i = first; i < 3; ++i) {
>       double mid = 0.0;
>       for (int j = 0; j < 3; ++j) mid += s.turn[i][j] * (out_.centre[j] - s.at[j]);
>       const double reach = std::fabs(s.turn[i][0]) * half.x + std::fabs(s.turn[i][1]) * half.y +
>                            std::fabs(s.turn[i][2]) * half.z;
>       const double k = s.kind == 3 ? s.k[1] : s.k[i];
>       const int face = low + 2 * i - (s.kind == 2 ? 0 : 4);
>       if (mid - reach > -k + 1e-6) open |= 1U << face;
>       if (mid + reach < k - 1e-6) open |= 1U << (face + 1);
>     }
>     return open == 63U ? 0U : open;
>   }
>
>   // Only its wide end: its side goes on from there.
>   std::uint32_t open_cone(const Shape& s) const {
>     const Vec3 half = 0.5 * (program_.bounds.hi - program_.bounds.lo);
>     double mid = 0.0;
>     for (int j = 0; j < 3; ++j) mid += s.turn[2][j] * (out_.centre[j] - s.at[j]);
>     const double reach = std::fabs(s.turn[2][0]) * half.x + std::fabs(s.turn[2][1]) * half.y +
>                          std::fabs(s.turn[2][2]) * half.z;
>     if (s.k[1] > s.k[0]) return mid + reach < s.k[2] - 1e-6 ? 4U : 0U;
>     return s.k[0] > s.k[1] && mid - reach > -s.k[2] + 1e-6 ? 2U : 0U;
>   }
>
>   // A whole chain of joins, or of cuts, at once. The negative of one is the other.
>   bool join(std::uint32_t i, bool flip, int waiting, int level) {
>     const bool least = (program_.tape[i].op == Op::Min) != flip;
>     std::vector<std::pair<std::uint32_t, bool>> open{{i, flip}};
>     std::vector<std::pair<std::uint32_t, bool>> others;
>     std::vector<Group> same[2];  // by flip
>     while (!open.empty()) {
>       auto [at, turned] = open.back();
>       open.pop_back();
>       while (program_.tape[at].op == Op::Neg) {
>         at = program_.tape[at].a;
>         turned = !turned;
>       }
>       const Instr& in = program_.tape[at];
>       if ((in.op == Op::Min || in.op == Op::Max) && ((in.op == Op::Min) != turned) == least) {
>         open.emplace_back(in.b, turned);
>         open.emplace_back(in.a, turned);
>       } else if (in.op == Op::Leaf) {
>         same[turned ? 1 : 0].push_back({in.a, shape_of(program_.leaves[in.a])});
>       } else {
>         others.emplace_back(at, turned);
>       }
>       if (others.size() + same[0].size() + same[1].size() + open.size() > kMostSteps) {
>         why_ = "it has too many shapes";
>         return false;
>       }
>     }
>     bool first = true;
>     for (const auto& [at, turned] : others) {
>       if (!add(at, turned, waiting + (first ? 0 : 1), level + 1)) return false;
>       if (!first) {
>         f::Step s{};
>         s.op = least ? f::kMinTop : f::kMaxTop;
>         s.upright = 1;
>         put(s);
>       }
>       first = false;
>     }
>     const auto next = [&](const Shape& s, std::uint32_t from, bool turned) {
>       leaf(s, from, turned, first ? f::kLoad : (least ? f::kMinLeaf : f::kMaxLeaf));
>       first = false;
>     };
>     for (const bool turned : {false, true}) {
>       std::vector<Group>& group = same[turned ? 1 : 0];
>       // Only where the boxes are joined: metal by a union, or air by cuts.
>       if (least != turned) {
>         for (Plates::Plate& p : Plates(group).find()) {
>           next(p.shape, Formula::kPlateFrom + static_cast<std::uint32_t>(out_.plates.size()),
>                turned);
>           out_.plates.push_back(std::move(p.faces));
>         }
>       }
>       for (const Group& g : group) {
>         if (!g.used) next(g.shape, g.leaf, turned);
>       }
>     }
>     return true;
>   }
>
>   const Program& program_;
>   Formula& out_;
>   std::string& why_;
>   bool bounded_ = false;  // the part has an end, and nothing in it is grown or shrunk
> };
>
> }  // namespace
>
> bool make_formula(const Program& program, Formula& out, std::string& why) {
>   out = {};
>   if (program.tape.empty()) {
>     why = "there is nothing in it";
>     return false;
>   }
>   for (const Leaf& leaf : program.leaves) {
>     if (leaf.kind > LeafKind::Torus) {
>       why = "it holds a solid from a file";
>       return false;
>     }
>   }
>   const Vec3 mid = 0.5 * (program.bounds.lo + program.bounds.hi);
>   if (std::isfinite(mid.x) && std::isfinite(mid.y) && std::isfinite(mid.z)) {
>     out.centre[0] = mid.x;
>     out.centre[1] = mid.y;
>     out.centre[2] = mid.z;
>   }
>   if (!Maker(program, out, why)
>            .add(static_cast<std::uint32_t>(program.tape.size() - 1), false, 0, 0)) {
>     return false;
>   }
>   out.grown = std::ranges::any_of(out.steps, [](const f::Step& s) { return s.op == f::kOffset; });
>   const Vec3 half = 0.5 * (program.bounds.hi - program.bounds.lo);
>   const double most = std::max({half.x, half.y, half.z});
>   if (std::isfinite(most) && most > 0.0 && !out.grown && out.steps.size() <= f::kMostActive) {
>     for (int i = 0; i < 3; ++i) {
>       const double own = i == 0 ? half.x : (i == 1 ? half.y : half.z);
>       out.cell[i] = static_cast<float>(std::max(1.001 * own, 0.4 * most) / 5.0);
>     }
>   }
>   return true;
> }
>
> }  // namespace fg::compile
> ```
<!-- context:end -->

## Connections
- [[Group_1]] - `contains` [EXTRACTED]
- [[Maker]] - `contains` [EXTRACTED]
- [[Plates]] - `contains` [EXTRACTED]
- [[algorithm]] - `imports` [EXTRACTED]
- [[cmath]] - `imports` [EXTRACTED]
- [[compileformula.h]] - `imports` [EXTRACTED]
- [[make_formula()]] - `contains` [EXTRACTED]
- [[shape_of()_2]] - `contains` [EXTRACTED]
- [[step_of()]] - `contains` [EXTRACTED]
- [[utility]] - `imports` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_342
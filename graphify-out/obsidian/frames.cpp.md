---
source_file: "src/process/frames.cpp"
type: "code"
community: "Community 78"
location: "L1"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_78
---

# frames.cpp

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

File [src/process/frames.cpp](vscode://file/C:/Users/3agamawy/fieldgeom/src/process/frames.cpp) · 206 lines

Recent commits:

- 2026-12-11 · `203cdb1b1` · Phase 2, first milestone: the first cut, stock states, frames, and limits of memory and time

Opening comment:

```cpp
// Units: millimetres. Sign convention of every field: NEGATIVE inside.
```

> [!abstract]- Full source (206 lines)
> ```cpp
> // Units: millimetres. Sign convention of every field: NEGATIVE inside.
> #include "fieldgeom/process/frames.h"
>
> #include <algorithm>
> #include <cmath>
>
> namespace fg::process {
>
> namespace {
>
> // The largest sum of a row of |a - identity|, rounded up.
> double off_identity(const Interval a[3][3]) {
>   double worst = 0.0;
>   for (int i = 0; i < 3; ++i) {
>     Interval row(0.0);
>     for (int j = 0; j < 3; ++j) {
>       row = row + abs(a[i][j] - Interval(i == j ? 1.0 : 0.0));
>     }
>     worst = std::max(worst, row.hi());
>   }
>   return worst;
> }
>
> // The map this frame -> its parent: the inverse of p -> (dot(p - origin, x), ...). The matrix M
> // of that map has the axes as its rows, and they are perpendicular only as far as their numbers
> // go. With E = I - M transpose(M), the inverse of M is transpose(M) (I + E + E^2 + ...), so no
> // entry of it is farther from transpose(M) than the sum of that series allows.
> bool inverse_of(const IAffine& down, const Vec3& origin, IAffine& up) {
>   Interval product[3][3];
>   for (int i = 0; i < 3; ++i) {
>     for (int j = 0; j < 3; ++j) {
>       product[i][j] =
>           down.m[i][0] * down.m[j][0] + down.m[i][1] * down.m[j][1] + down.m[i][2] * down.m[j][2];
>     }
>   }
>   const double e = off_identity(product);
>   if (!(e < 0.5)) {
>     return false;
>   }
>   double widest = 0.0;  // the largest sum of a row of |transpose(M)|
>   for (int i = 0; i < 3; ++i) {
>     const Interval row = abs(down.m[0][i]) + abs(down.m[1][i]) + abs(down.m[2][i]);
>     widest = std::max(widest, row.hi());
>   }
>   const double slack = (Interval(widest) * Interval(e) / (Interval(1.0) - Interval(e))).hi();
>   for (int i = 0; i < 3; ++i) {
>     for (int j = 0; j < 3; ++j) {
>       up.m[i][j] = down.m[j][i] + Interval(-slack, slack);
>     }
>   }
>   up.c = IVec3(origin);
>   return true;
> }
>
> Interval stretch_of(const IAffine& a) {
>   Interval product[3][3];
>   for (int i = 0; i < 3; ++i) {
>     for (int j = 0; j < 3; ++j) {
>       product[i][j] = a.m[0][i] * a.m[0][j] + a.m[1][i] * a.m[1][j] + a.m[2][i] * a.m[2][j];
>     }
>   }
>   const double e = std::min(off_identity(product), 1.0);
>   return {sqrt(Interval(1.0) - Interval(e)).lo(), sqrt(Interval(1.0) + Interval(e)).hi()};
> }
>
> }  // namespace
>
> Frames::Frames() { frames_.push_back({"machine", FrameId{0}, Frame3{}, IAffine{}, IAffine{}}); }
>
> FrameId Frames::add(std::string name, FrameId parent, const Frame3& placed, std::string* why) {
>   const auto refuse = [&](std::string what) {
>     if (why != nullptr) *why = std::move(what);
>     return FrameId{0};
>   };
>   if (!has(parent)) {
>     return refuse("the frame it is placed in does not exist");
>   }
>   if (name.empty() || find(name).v != 0) {
>     return refuse(name.empty() ? "a frame needs a name"
>                                : "there is a frame called \"" + name + "\" already");
>   }
>   const Vec3& x = placed.x;
>   const Vec3& y = placed.y;
>   const Vec3& z = placed.z;
>   const double off =
>       std::max({std::fabs(dot(x, x) - 1.0), std::fabs(dot(y, y) - 1.0), std::fabs(dot(z, z) - 1.0),
>                 std::fabs(dot(x, y)), std::fabs(dot(y, z)), std::fabs(dot(z, x))});
>   if (!is_finite(placed.origin) || !(off <= 1e-9) || !(dot(cross(x, y), z) > 0.0)) {
>     return refuse("frame \"" + name +
>                   "\": its axes must be of unit length, perpendicular and right-handed");
>   }
>   One one;
>   one.name = std::move(name);
>   one.parent = parent;
>   one.placed = placed;
>   one.down = world_to_frame(placed);
>   if (!inverse_of(one.down, placed.origin, one.up)) {
>     return refuse("frame \"" + one.name + "\": its axes cannot be turned back");
>   }
>   frames_.push_back(std::move(one));
>   return FrameId{static_cast<std::uint32_t>(frames_.size())};
> }
>
> std::string Frames::name(FrameId frame) const {
>   return has(frame) ? frames_[frame.v - 1].name : "frame #" + std::to_string(frame.v);
> }
>
> FrameId Frames::find(std::string_view name) const {
>   for (std::size_t i = 0; i < frames_.size(); ++i) {
>     if (frames_[i].name == name) return FrameId{static_cast<std::uint32_t>(i + 1)};
>   }
>   return FrameId{0};
> }
>
> FrameId Frames::parent(FrameId frame) const {
>   return has(frame) ? frames_[frame.v - 1].parent : FrameId{0};
> }
>
> std::vector<Frame3> Frames::chain(FrameId frame) const {
>   std::vector<Frame3> out;
>   for (FrameId f = frame; has(f) && f.v != 1; f = frames_[f.v - 1].parent) {
>     out.push_back(frames_[f.v - 1].placed);
>   }
>   std::reverse(out.begin(), out.end());
>   return out;
> }
>
> bool Frames::between(FrameId from, FrameId to, Link& out) const {
>   if (!has(from) || !has(to)) {
>     return false;
>   }
>   // Up from `from` to machine zero, then down to `to`. A frame is always made after its parent,
>   // so the walk ends.
>   IAffine map;
>   for (FrameId f = from; f.v != 1; f = frames_[f.v - 1].parent) {
>     map = then(map, frames_[f.v - 1].up);
>   }
>   std::vector<FrameId> down;
>   for (FrameId f = to; f.v != 1; f = frames_[f.v - 1].parent) {
>     down.push_back(f);
>   }
>   for (auto it = down.rbegin(); it != down.rend(); ++it) {
>     map = then(map, frames_[it->v - 1].down);
>   }
>   out.map = map;
>   out.stretch = stretch_of(map);
>   return true;
> }
>
> bool Frames::move(const Placed& point, FrameId to, IVec3& out) const {
>   Link link;
>   if (!between(point.frame, to, link)) {
>     return false;
>   }
>   out = point.frame == to ? IVec3(point.p) : link.map.apply(IVec3(point.p));
>   return true;
> }
>
> std::optional<Diagnostic> probe(const Frames& frames, const FramedField& field,
>                                 std::span<const Placed> points, std::span<eval::Sample> out,
>                                 Mixing mixing, std::span<double> moved,
>                                 const eval::EvalOptions& options) {
>   const auto refuse = [&](std::string code, std::string message) {
>     Diagnostic d;
>     d.severity = Severity::Error;
>     d.code = std::move(code);
>     d.message = std::move(message);
>     d.effect = "Nothing was answered.";
>     return d;
>   };
>   if (field.program == nullptr || !frames.has(field.frame)) {
>     return refuse("frames.field", "the field has no program, or its frame does not exist");
>   }
>   if (out.size() < points.size()) {
>     return refuse("frames.room", "there is room for fewer answers than there are points");
>   }
>   for (const Placed& p : points) {
>     if (!frames.has(p.frame)) {
>       return refuse("frames.unknown",
>                     "a point is given in " + frames.name(p.frame) + ", which does not exist");
>     }
>     if (mixing == Mixing::Refuse && !(p.frame == field.frame)) {
>       return refuse("frames.mixed", "a point given in frame \"" + frames.name(p.frame) +
>                                         "\" was asked of a field in frame \"" +
>                                         frames.name(field.frame) +
>                                         "\". Ask with Mixing::Move to have it moved there first");
>     }
>   }
>   for (std::size_t i = 0; i < points.size(); ++i) {
>     IVec3 box;
>     frames.move(points[i], field.frame, box);
>     // A point that is in the field's frame already is not moved, and nothing is added.
>     const bool there = points[i].frame == field.frame;
>     const double spread = there ? 0.0 : rad(box);
>     out[i] = eval::evaluate(*field.program, there ? points[i].p : box.mid(), options).sample;
>     if (out[i].status != eval::Status::Unknown) {
>       out[i].error_bound = (Interval(out[i].error_bound) + Interval(spread)).hi();
>     }
>     if (i < moved.size()) {
>       moved[i] = spread;
>     }
>   }
>   return std::nullopt;
> }
>
> }  // namespace fg::process
> ```
<!-- context:end -->

## Connections
- [[FramesFrames()]] - `contains` [EXTRACTED]
- [[Framesadd()]] - `contains` [EXTRACTED]
- [[Framesbetween()]] - `contains` [EXTRACTED]
- [[Frameschain()]] - `contains` [EXTRACTED]
- [[Framesfind()]] - `contains` [EXTRACTED]
- [[Framesmove()]] - `contains` [EXTRACTED]
- [[Framesname()]] - `contains` [EXTRACTED]
- [[Framesparent()]] - `contains` [EXTRACTED]
- [[algorithm]] - `imports` [EXTRACTED]
- [[cmath]] - `imports` [EXTRACTED]
- [[frames.h]] - `imports` [EXTRACTED]
- [[inverse_of()]] - `contains` [EXTRACTED]
- [[off_identity()]] - `contains` [EXTRACTED]
- [[probe()_3]] - `contains` [EXTRACTED]
- [[stretch_of()]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_78
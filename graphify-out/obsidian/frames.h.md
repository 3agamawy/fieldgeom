---
source_file: "include/fieldgeom/process/frames.h"
type: "code"
community: "Community 185"
location: "L1"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_185
---

# frames.h

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

File [include/fieldgeom/process/frames.h](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/process/frames.h) · 106 lines

Recent commits:

- 2026-12-11 · `203cdb1b1` · Phase 2, first milestone: the first cut, stock states, frames, and limits of memory and time

Opening comment:

```cpp
// The frames of a setup, from machine zero down to the tool, and points that say which frame
// they are in (docs/specs/PHASE_2_M1.md, step #32; docs/ARCHITECTURE.md, sections 7.5 and 12.4).
//
// Units: millimetres. Sign convention of every field: NEGATIVE inside.
//
// Every frame is placed in one other frame, and the chain ends at machine zero. A transform
// between two frames is kept in float64 as an enclosure: a map whose entries are intervals that
// contain the map the frames' numbers state. A coordinate is never rounded to float32 here.
```

> [!abstract]- Full source (106 lines)
> ```cpp
> // The frames of a setup, from machine zero down to the tool, and points that say which frame
> // they are in (docs/specs/PHASE_2_M1.md, step #32; docs/ARCHITECTURE.md, sections 7.5 and 12.4).
> //
> // Units: millimetres. Sign convention of every field: NEGATIVE inside.
> //
> // Every frame is placed in one other frame, and the chain ends at machine zero. A transform
> // between two frames is kept in float64 as an enclosure: a map whose entries are intervals that
> // contain the map the frames' numbers state. A coordinate is never rounded to float32 here.
> #pragma once
>
> #include <cstdint>
> #include <memory>
> #include <optional>
> #include <span>
> #include <string>
> #include <string_view>
> #include <vector>
>
> #include "fieldgeom/compile/program.h"
> #include "fieldgeom/core/diagnostic.h"
> #include "fieldgeom/core/interval.h"
> #include "fieldgeom/core/ivec.h"
> #include "fieldgeom/core/vec.h"
> #include "fieldgeom/eval/evaluator.h"
>
> namespace fg::process {
>
> struct FrameId {
>   std::uint32_t v = 0;  // 0: no frame
>   friend constexpr bool operator==(const FrameId&, const FrameId&) = default;
> };
>
> // The transform from the coordinates of one frame to those of another.
> struct Link {
>   IAffine map;            // contains the map the frames state
>   Interval stretch{1.0};  // a length after the map is a length before it times a factor in here
> };
>
> // A point and the frame its coordinates are in.
> struct Placed {
>   FrameId frame;
>   Vec3 p;
> };
>
> class Frames {
>  public:
>   Frames();  // holds one frame: machine zero
>   static constexpr FrameId machine() { return {1}; }
>
>   // A new frame, placed in `parent`: `placed` gives its origin and its three axes in the
>   // parent's coordinates. No frame (v == 0), with `why` filled in, when the parent does not
>   // exist, the name is empty or taken, or the axes are not of unit length, perpendicular and
>   // right-handed within 1e-9.
>   FrameId add(std::string name, FrameId parent, const Frame3& placed, std::string* why = nullptr);
>
>   bool has(FrameId frame) const { return frame.v >= 1 && frame.v <= frames_.size(); }
>   std::string name(FrameId frame) const;  // "frame #n" for one that does not exist
>   FrameId find(std::string_view name) const;
>   FrameId parent(FrameId frame) const;
>   std::size_t size() const { return frames_.size(); }
>
>   // The frames from machine zero down to `frame`, the outermost first, each as it is placed in
>   // the one before it. Empty for machine zero.
>   std::vector<Frame3> chain(FrameId frame) const;
>
>   // The transform from `from` to `to`. False when one of them does not exist.
>   bool between(FrameId from, FrameId to, Link& out) const;
>   // The point in the coordinates of `to`: a box that contains it.
>   bool move(const Placed& point, FrameId to, IVec3& out) const;
>
>  private:
>   struct One {
>     std::string name;
>     FrameId parent;
>     Frame3 placed;
>     IAffine down;  // parent -> this frame
>     IAffine up;    // this frame -> parent
>   };
>   std::vector<One> frames_;  // frame v is entry v - 1
> };
>
> // A field and the frame its coordinates are in.
> struct FramedField {
>   FrameId frame;
>   std::shared_ptr<const compile::Program> program;
> };
>
> // What to do with a point that is not in the field's frame.
> enum class Mixing : std::uint8_t {
>   Refuse,  // answer nothing and say which two frames were mixed
>   Move,    // move the point into the field's frame first
> };
>
> // The field at points that say their frame. `out` must be as long as `points`.
> //
> // Under Refuse, the first point of another frame ends the call: nothing is answered, and the
> // diagnostic (code "frames.mixed") names the point's frame and the field's. Under Move such a
> // point is moved through the chain of frames. It lands in a box, the field is asked at the
> // middle of the box, and the radius of the box is added to the error bound of the answer: a
> // field changes by at most 1 per mm. `moved`, when given, receives that radius for every point.
> std::optional<Diagnostic> probe(const Frames& frames, const FramedField& field,
>                                 std::span<const Placed> points, std::span<eval::Sample> out,
>                                 Mixing mixing = Mixing::Refuse, std::span<double> moved = {},
>                                 const eval::EvalOptions& options = {});
>
> }  // namespace fg::process
> ```
<!-- context:end -->

## Connections
- [[FrameId]] - `contains` [EXTRACTED]
- [[FramedField]] - `contains` [EXTRACTED]
- [[Frames]] - `contains` [EXTRACTED]
- [[Link]] - `contains` [EXTRACTED]
- [[Memory_4]] - `imports` [EXTRACTED]
- [[Mixing]] - `contains` [EXTRACTED]
- [[Placed_1]] - `contains` [EXTRACTED]
- [[cstdint]] - `imports` [EXTRACTED]
- [[diagnostic.h]] - `imports` [EXTRACTED]
- [[evaluator.h]] - `imports` [EXTRACTED]
- [[frames.cpp]] - `imports` [EXTRACTED]
- [[frames_test.cpp]] - `imports` [EXTRACTED]
- [[interval.h]] - `imports` [EXTRACTED]
- [[ivec.h]] - `imports` [EXTRACTED]
- [[optional_6]] - `imports` [EXTRACTED]
- [[program.h]] - `imports` [EXTRACTED]
- [[span_51]] - `imports` [EXTRACTED]
- [[stock.h]] - `imports` [EXTRACTED]
- [[string_148]] - `imports` [EXTRACTED]
- [[string_view_45]] - `imports` [EXTRACTED]
- [[vec.h]] - `imports` [EXTRACTED]
- [[vector_167]] - `imports` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_185
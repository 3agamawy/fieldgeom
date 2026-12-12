---
source_file: "include/fieldgeom/sweep/sweep.h"
type: "code"
community: "Community 185"
location: "L1"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_185
---

# sweep.h

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

File [include/fieldgeom/sweep/sweep.h](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/sweep/sweep.h) · 132 lines

Recent commits:

- 2026-12-11 · `203cdb1b1` · Phase 2, first milestone: the first cut, stock states, frames, and limits of memory and time

Opening comment:

```cpp
// The solid that the shape of a tool sweeps along straight moves, as a field
// (docs/ARCHITECTURE.md, sections 3.2 and 8; docs/specs/PHASE_2_M1.md, C1 and #31).
//
// Sign convention: NEGATIVE inside.
//
// The field at a point is the least distance to the tool over every place the tool takes. Outside
// the swept solid that is the true distance. Inside it is only the deepest the point lies in the
// tool at one place, which is never deeper than the point lies in the swept solid: there the
// value is an upper bound of the signed distance, and says so. A point of the surface found near
// the answer lifts it to a value with both ends (see SweptSample::has_closest).
```

> [!abstract]- Full source (132 lines)
> ```cpp
> // The solid that the shape of a tool sweeps along straight moves, as a field
> // (docs/ARCHITECTURE.md, sections 3.2 and 8; docs/specs/PHASE_2_M1.md, C1 and #31).
> //
> // Sign convention: NEGATIVE inside.
> //
> // The field at a point is the least distance to the tool over every place the tool takes. Outside
> // the swept solid that is the true distance. Inside it is only the deepest the point lies in the
> // tool at one place, which is never deeper than the point lies in the swept solid: there the
> // value is an upper bound of the signed distance, and says so. A point of the surface found near
> // the answer lifts it to a value with both ends (see SweptSample::has_closest).
> #pragma once
>
> #include <array>
> #include <cstdint>
> #include <memory>
> #include <span>
> #include <string>
> #include <vector>
>
> #include "fieldgeom/core/distance_class.h"
> #include "fieldgeom/core/interval.h"
> #include "fieldgeom/core/ivec.h"
> #include "fieldgeom/core/vec.h"
> #include "fieldgeom/sweep/profile.h"
>
> namespace fg::sweep {
>
> // One straight move: where the tip of the tool is at its start and at its end. The axis of the
> // tool is +z of the frame the moves are given in, all along the move.
> struct Move {
>   Vec3 from;
>   Vec3 to;
>   friend constexpr bool operator==(const Move&, const Move&) = default;
> };
>
> // The least distance of one stage over one move, enclosed, and where along the move (0 to 1) the
> // least was seen. `at` is a guide, never a part of a bound.
> struct Least {
>   Interval value;
>   double at = 0.0;
> };
>
> // How the least over one move is found. Behind an interface, so that another way can take its
> // place (the method for curved moves comes with C3).
> class SweepMethod {
>  public:
>   virtual ~SweepMethod() = default;
>   // `q` is the point as seen from the start of the move (the point minus Move::from) and `m` the
>   // move (to minus from). Encloses the least, over t in [0, 1], of stage_distance at q - t m.
>   virtual Least eval(const Stage& stage, const IVec3& q, const IVec3& m) const = 0;
>   // The same for a box of points: encloses the least of every one of them.
>   virtual Interval range(const Stage& stage, const IVec3& q, const IVec3& m) const = 0;
>   // What the field of one stage over one move promises.
>   virtual DistanceClass distance_class() const = 0;
> };
>
> // The method for straight moves. A stage is convex, so its distance along a straight move is a
> // convex function of t. A move across the axis has its least in closed form. Any other move is
> // sampled where the least must be, and chords through the samples bound the function from below
> // between them: the answer has both ends, whatever the samples were.
> const SweepMethod& linear_move_sweep();
>
> struct SweptSample {
>   // The field at the point. When lower_ok, the true signed distance to the swept solid is at
>   // least value.lo(); when upper_ok, at most value.hi().
>   Interval value;
>   bool lower_ok = false;
>   bool upper_ok = true;
>   // When has_closest: a box that contains a point lying exactly on the surface of the swept
>   // solid. One end of the box was found inside the solid and the other outside it.
>   IVec3 closest;
>   bool has_closest = false;
>   Vec3 gradient;            // unit vector, the direction in which the field grows
>   std::uint32_t move = 0;   // the move the answer comes from
>   std::uint32_t stage = 0;  // the stage of the tool the answer comes from
> };
>
> struct SweptRange {
>   Interval value;  // encloses the field at every point of the box
>   bool lower_ok = false;
>   bool upper_ok = true;
> };
>
> class Swept {
>  public:
>   // Null, with `why` filled in, when the tool or a move cannot be used: see problem_of(), and
>   // every move must have finite ends. At least one move.
>   static std::shared_ptr<const Swept> make(Profile tool, std::vector<Move> moves,
>                                            std::string* why = nullptr);
>
>   // A move whose box is certainly farther than the best answer so far is not asked. That changes
>   // no bit of the answer: the lower end of every move is never below what its box says.
>   SweptSample eval(const Vec3& p) const { return sample(p, cull_); }
>   SweptRange range(const IVec3& box) const { return over(box, cull_); }
>   // The same with every move asked. For the tests that compare the two.
>   SweptSample eval_all(const Vec3& p) const { return sample(p, false); }
>   SweptRange range_all(const IVec3& box) const { return over(box, false); }
>
>   const Profile& tool() const { return tool_; }
>   std::span<const Move> moves() const { return moves_; }
>   const Box3& bounds() const { return bounds_; }                  // contains the whole swept solid
>   const std::array<std::uint8_t, 32>& id() const { return id_; }  // a hash of tool and moves
>   // The same tool along the first `count` moves only. Null when count is 0 or too large.
>   std::shared_ptr<const Swept> first(std::size_t count) const;
>   // The same swept solid, whose eval() and range() ask every move. The same id.
>   std::shared_ptr<const Swept> asking_every_move() const;
>   // How many of the moves a point has to ask: those whose box is not certainly farther than the
>   // answer. For reports.
>   std::size_t asked(const Vec3& p) const;
>
>  private:
>   struct Plain {
>     Interval value;
>     std::uint32_t move = 0;
>     std::uint32_t stage = 0;
>     double at = 0.0;
>   };
>   Swept() = default;
>   Plain plain(const IVec3& p, bool cull, bool box) const;
>   SweptSample sample(const Vec3& p, bool cull) const;
>   SweptRange over(const IVec3& box, bool cull) const;
>
>   Profile tool_;
>   std::vector<Move> moves_;
>   std::vector<Box3> boxes_;   // by move: a box that contains what the tool sweeps on that move
>   std::vector<IVec3> spans_;  // by move: to - from
>   Box3 bounds_;
>   std::array<std::uint8_t, 32> id_{};
>   bool cull_ = true;
> };
>
> }  // namespace fg::sweep
> ```
<!-- context:end -->

## Connections
- [[Array_15]] - `imports` [EXTRACTED]
- [[Least]] - `contains` [EXTRACTED]
- [[Memory_4]] - `imports` [EXTRACTED]
- [[Move]] - `contains` [EXTRACTED]
- [[SweepMethod]] - `contains` [EXTRACTED]
- [[Swept]] - `contains` [EXTRACTED]
- [[SweptRange]] - `contains` [EXTRACTED]
- [[SweptSample]] - `contains` [EXTRACTED]
- [[benchmain.cpp]] - `imports` [EXTRACTED]
- [[cstdint]] - `imports` [EXTRACTED]
- [[cut_support.h]] - `imports` [EXTRACTED]
- [[distance_class.h]] - `imports` [EXTRACTED]
- [[interval.h]] - `imports` [EXTRACTED]
- [[ivec.h]] - `imports` [EXTRACTED]
- [[profile.h]] - `imports` [EXTRACTED]
- [[program.h]] - `imports` [EXTRACTED]
- [[span_51]] - `imports` [EXTRACTED]
- [[stock.h]] - `imports` [EXTRACTED]
- [[string_148]] - `imports` [EXTRACTED]
- [[sweep.cpp]] - `imports` [EXTRACTED]
- [[sweep_test.cpp]] - `imports` [EXTRACTED]
- [[vec.h]] - `imports` [EXTRACTED]
- [[vector_167]] - `imports` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_185
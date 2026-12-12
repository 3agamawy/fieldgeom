---
source_file: "include/fieldgeom/sweep/profile.h"
type: "code"
community: "Community 185"
location: "L1"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_185
---

# profile.h

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

File [include/fieldgeom/sweep/profile.h](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/sweep/profile.h) · 75 lines

Recent commits:

- 2026-12-11 · `203cdb1b1` · Phase 2, first milestone: the first cut, stock states, frames, and limits of memory and time

Opening comment:

```cpp
// The shape of a tool as geometry: round stages stacked about one axis (docs/ARCHITECTURE.md,
// section 8; docs/specs/PHASE_2_M1.md, C1).
//
// Sign convention: NEGATIVE inside.
//
// A tool is given in (r, z): r is the distance from its axis, z runs along the axis, and the tip
// is at z = 0 with the tool above it. Every number of a stage is an interval. A nominal tool has
// thin ones. A measured tool (step #13) has the widths of its measurement, and its distance is
// then the enclosure of the distances of every tool those numbers allow: the lower end belongs to
// the largest such tool, the upper end to the smallest.
```

> [!abstract]- Full source (75 lines)
> ```cpp
> // The shape of a tool as geometry: round stages stacked about one axis (docs/ARCHITECTURE.md,
> // section 8; docs/specs/PHASE_2_M1.md, C1).
> //
> // Sign convention: NEGATIVE inside.
> //
> // A tool is given in (r, z): r is the distance from its axis, z runs along the axis, and the tip
> // is at z = 0 with the tool above it. Every number of a stage is an interval. A nominal tool has
> // thin ones. A measured tool (step #13) has the widths of its measurement, and its distance is
> // then the enclosure of the distances of every tool those numbers allow: the lower end belongs to
> // the largest such tool, the upper end to the smallest.
> #pragma once
>
> #include <cstdint>
> #include <string>
> #include <vector>
>
> #include "fieldgeom/core/interval.h"
> #include "fieldgeom/core/ivec.h"
> #include "fieldgeom/core/patch_id.h"
> #include "fieldgeom/core/vec.h"
>
> namespace fg::sweep {
>
> // One stage: every point within `radius` of the axis between `bottom` and `top`, with its lower
> // outer corner rounded by `corner`. corner = 0 is a flat end, corner = radius a ball end, between
> // the two a bull nose. `role` says which zone of the tool the stage is (core/patch_id.h).
> struct Stage {
>   Interval radius{0.0};
>   Interval corner{0.0};
>   Interval bottom{0.0};
>   Interval top{0.0};
>   SurfaceRole role = SurfaceRole::CuttingFlute;
>   friend bool operator==(const Stage&, const Stage&) = default;
> };
>
> // The stages of one tool, the lowest first. Its solid is their union.
> struct Profile {
>   std::vector<Stage> stages;
>   friend bool operator==(const Profile&, const Profile&) = default;
> };
>
> // Nominal tools: one cutting stage from the tip up to `length`.
> Profile ball_end(double radius, double length);
> Profile flat_end(double radius, double length);
> Profile bull_nose(double radius, double corner, double length);
> // The same tool with one more stage on top, from the top of the last one up by `length`.
> Profile with_stage(Profile tool, double radius, double length, SurfaceRole role);
>
> // What is wrong with the profile, in words. Empty when it can be used: at least one stage, every
> // number finite, 0 <= corner <= radius, radius > 0, and top at or above bottom + corner.
> std::string problem_of(const Profile& tool);
>
> // The signed distance from a point at distance `r` (>= 0) from the axis and height `z` to one
> // stage, as an enclosure. `r` and `z` may be ranges: the result then encloses the distance at
> // every point of them. Exact inside and outside for thin numbers, up to rounding.
> Interval stage_distance(const Stage& stage, const Interval& r, const Interval& z);
>
> // The direction in which the distance to the stage grows fastest at (r, z), as (d/dr, d/dz), from
> // plain numbers at the middle of the stage's intervals. A unit vector. It is a guide for where to
> // look, never a part of a bound.
> struct Slope {
>   double r = 0.0;
>   double z = 1.0;
> };
> Slope stage_slope(const Stage& stage, double r, double z);
>
> // The box of the tool in its own frame: the largest radius and the range of z.
> struct Extent {
>   double radius = 0.0;
>   double bottom = 0.0;
>   double top = 0.0;
> };
> Extent extent_of(const Profile& tool);
>
> }  // namespace fg::sweep
> ```
<!-- context:end -->

## Connections
- [[Extent]] - `contains` [EXTRACTED]
- [[Profile]] - `contains` [EXTRACTED]
- [[Slope]] - `contains` [EXTRACTED]
- [[Stage]] - `contains` [EXTRACTED]
- [[cstdint]] - `imports` [EXTRACTED]
- [[interval.h]] - `imports` [EXTRACTED]
- [[ivec.h]] - `imports` [EXTRACTED]
- [[patch_id.h]] - `imports` [EXTRACTED]
- [[profile.cpp]] - `imports` [EXTRACTED]
- [[string_148]] - `imports` [EXTRACTED]
- [[sweep.h]] - `imports` [EXTRACTED]
- [[vec.h]] - `imports` [EXTRACTED]
- [[vector_167]] - `imports` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_185
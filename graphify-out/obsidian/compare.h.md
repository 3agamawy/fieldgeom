---
source_file: "include/fieldgeom/scan/compare.h"
type: "code"
community: "Community 185"
location: "L1"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_185
---

# compare.h

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

File [include/fieldgeom/scan/compare.h](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/scan/compare.h) · 85 lines

Recent commits:

- 2026-12-11 · `e7fd5d6b8` · Phase 1.5: three surface paths, scan read-outs, curvature, making checks, round features and their edits

Opening comment:

```cpp
// Sign convention: NEGATIVE inside (union = min). Units: millimetres.
//
// A scan compared with a part, in both directions (docs/specs/PHASE_1_5.md, step #9).
//
// From the scan to the part: the field is asked at the scan's points, and read_out() keeps the
// answers apart by what the field could say. A certified answer is the deviation within its
// bound. A bound-only answer says that the point is at least so far from the part, and not how
// far. An unknown answer says nothing. The three are never added into one number.
//
// From the part to the scan: coverage() takes points on the faces of the part and asks, for each,
// whether the scan has a triangle within a stated reach. A face none of whose points the scan
// reaches was not scanned, or is not there: a missing boss, a blind spot.
```

> [!abstract]- Full source (85 lines)
> ```cpp
> // Sign convention: NEGATIVE inside (union = min). Units: millimetres.
> //
> // A scan compared with a part, in both directions (docs/specs/PHASE_1_5.md, step #9).
> //
> // From the scan to the part: the field is asked at the scan's points, and read_out() keeps the
> // answers apart by what the field could say. A certified answer is the deviation within its
> // bound. A bound-only answer says that the point is at least so far from the part, and not how
> // far. An unknown answer says nothing. The three are never added into one number.
> //
> // From the part to the scan: coverage() takes points on the faces of the part and asks, for each,
> // whether the scan has a triangle within a stated reach. A face none of whose points the scan
> // reaches was not scanned, or is not there: a missing boss, a blind spot.
> #pragma once
>
> #include <cstddef>
> #include <cstdint>
> #include <span>
> #include <string>
> #include <vector>
>
> #include "fieldgeom/core/patch_id.h"
> #include "fieldgeom/core/vec.h"
> #include "fieldgeom/eval/evaluator.h"
> #include "fieldgeom/io/stl.h"
>
> namespace fg::scan {
>
> inline constexpr std::size_t kNone = static_cast<std::size_t>(-1);
>
> struct ReadOut {
>   std::uint64_t samples = 0;
>
>   // Certified: value - error_bound <= deviation <= value + error_bound.
>   std::uint64_t certified = 0;
>   std::size_t worst = kNone;  // the certified sample of the largest size, kNone when there is none
>   double most_out = 0.0;      // the largest certified deviation outside the part (0: none)
>   double most_in = 0.0;       // the largest inside, a negative number (0: none)
>   double mean_size = 0.0;     // the mean of the sizes of the certified deviations
>   double widest_bound = 0.0;  // the widest error bound among the certified
>
>   // Bound-only: the point is at least abs(value) - error_bound from the part.
>   std::uint64_t bound_only = 0;
>   std::size_t farthest = kNone;  // the bound-only sample with the largest such lower bound
>   double at_least = 0.0;         // that lower bound, mm (0: none, or none above 0)
>
>   std::uint64_t unknown = 0;
> };
>
> // The classes add up: certified + bound_only + unknown == samples.
> ReadOut read_out(std::span<const eval::Sample> samples);
>
> struct FaceCover {
>   PatchId face;
>   std::uint64_t points = 0;   // points of the part on this face
>   std::uint64_t covered = 0;  // of those, the ones the scan reaches
>   double share() const {
>     return points == 0 ? 0.0 : static_cast<double>(covered) / static_cast<double>(points);
>   }
>   bool flagged() const { return points > 0 && covered == 0; }  // the scan shows none of it
> };
>
> struct Coverage {
>   double reach = 0.0;            // mm: a point is covered when a triangle is no farther than this
>   std::vector<FaceCover> faces;  // sorted by the record's bits
>   std::uint64_t points = 0;
>   std::uint64_t covered = 0;
>   std::uint64_t flagged = 0;  // faces at 0%
>   std::string note;           // no answer: why
> };
>
> // `points[i]` lies on the face `faces[i]` of the part. The distance from a point to the scan is
> // the exact distance to its nearest triangle, so a point over the middle of a large triangle is
> // covered. `reach` must be above 0.
> //
> // `normals[i]`, when given: the normal of the part at points[i]. Then a triangle shows a point
> // only when it also lies along the surface there, its plane within 60 degrees of the part's.
> // Without the normals a face that was never scanned counts as shown along its edges, where the
> // scan of the faces next to it passes within the reach, and is not flagged.
> Coverage coverage(std::span<const Vec3> points, std::span<const PatchId> faces,
>                   const io::TriangleMesh& scan, double reach, std::span<const Vec3> normals = {});
>
> // The distance from p to the triangle (a, b, c).
> double distance_to_triangle(const Vec3& p, const Vec3& a, const Vec3& b, const Vec3& c);
>
> }  // namespace fg::scan
> ```
<!-- context:end -->

## Connections
- [[Coverage]] - `contains` [EXTRACTED]
- [[FaceCover]] - `contains` [EXTRACTED]
- [[ReadOut]] - `contains` [EXTRACTED]
- [[checks.h]] - `imports` [EXTRACTED]
- [[compare.cpp]] - `imports` [EXTRACTED]
- [[cstddef]] - `imports` [EXTRACTED]
- [[cstdint]] - `imports` [EXTRACTED]
- [[evaluator.h]] - `imports` [EXTRACTED]
- [[patch_id.h]] - `imports` [EXTRACTED]
- [[scan_test.cpp]] - `imports` [EXTRACTED]
- [[span_51]] - `imports` [EXTRACTED]
- [[stl.h]] - `imports` [EXTRACTED]
- [[string_148]] - `imports` [EXTRACTED]
- [[vec.h]] - `imports` [EXTRACTED]
- [[vector_167]] - `imports` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_185
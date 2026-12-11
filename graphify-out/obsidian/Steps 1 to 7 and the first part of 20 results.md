---
source_file: "docs/reports/STEPS_1_TO_7.md"
type: "document"
community: "Community 143"
location: "L1"
tags:
  - graphify/document
  - graphify/EXTRACTED
  - community/Community_143
---

# Steps #1 to #7 and the first part of #20: results

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[reportsSTEPS_1_TO_7|docs/reports/STEPS_1_TO_7.md]]
> **Steps #1 to #7 and the first part of #20: results**
>
> The marks are in [[specsSTEPS_1_TO_7|specs/STEPS_1_TO_7.md]]. Every number below was measured
> on the development computer (i7-8700K, GTX 1080), through `tools/gentle.ps1`, on the days given.
> Before the first step the whole suite passed with MSVC: 504 of 504 tests.
>
> **#1. The provenance record: built on 2026-12-10**
>
> **Implemented & Measured.** `PatchId` is one record of 64 bits,
> `(surface_role, op_id, parent_a, parent_b)` in 8, 20, 18 and 18 bits
> (`include/fieldgeom/core/patch_id.h`; `DECISIONS.md`, U43). It is formed in one function,
> `compile::patch_of`.
>
> | # | Mark | Result |
> |---|---|---|
> | 60 | Layout | **pass.** Size 8, alignment 8, every field's place and width and every role's value are pinned by `PatchId.TheLayoutIsPinned` and `EveryRoleKeepsItsValueAndItsName` |
> | 61 | Round trip | **pass.** 100,000 seeded tuples and the extremes of every field come back, as bits and as text. A tuple outside the limits is refused |
> | 62 | Same bits everywhere | **pass.** A record of each of the 11 roles goes through the text form and the JSON of the service and comes back with the same bits. The reference and the GPU path name the same record wherever they name the same face (the tests of step #2 below compare them at 46,000 points) |
> | 63 | Limits | **pass.** A node id of 1,048,575 compiles and 1,048,576 is refused; 262,143 placements compile and 262,144 are refused, both with `identity.limit` |
> | 64 | No regression | **pass.** MSVC: 515 of 515 tests, the 504 from before and 11 new. clang-cl ran with step #2: 520 of 520. The drawn surface of the seven examples in `tests/data/shape` has the same SHA-256 as before the change, with both compilers (`SurfaceGolden`) |
> | 65 | Clients | **pass.** `fg probe` prints the record and `--json` carries it as `"provenance"`, and so do `fg simulate`, the service's face description and Python (`Result.patch`, `distances(..., faces=True)`). The viewer's page builds, its type check passes and 15 of 15 of its tests pass, with one optional type added and nothing else changed |
>
> **What was not changed, on purpose.** The GPU's own structures and the bricks keep the compact
> pair (`solid`, `face`) they had, and the host turns it into the record. The algorithm that forms
> the surface is untouched: `src/mesh/surface.cpp` changed in one line, the key it sorts patches by.
> After this report, on 2026-12-11, the owner asked for the sizes of a design in the viewer's panel
> (`DECISIONS.md`, U48). That change is apart from steps #1 to #7. It adds to `apps/service/face.cpp`
> and to the page, and leaves the forming of the surface as it is (`reports/VIEWER_FIXES.md`, last
> section).
> `FeatureFace` and the roles of cuts, tools and blends are reserved and not given out.
>
> **New limits, for your review at GATE 1 (U43).** A node id up to 1,048,575, a face number up to
> 262,142, and 262,143 placements. Before, the record was 16 bytes and had no such limits. The
> engine's own limit on placed solids is 200,000, below the record's. A record of 16 bytes would lift
> them all, at twice the size.
>
> **#2. Float32 and a part far from the origin: checked on 2026-12-10**
>
> **Implemented & Measured.** Nothing of the engine had to change. A point reaches the GPU in
> float64 and becomes float32 only in the frame of its brick (`brep/brick_kernel.h`, `lookup`) or of
> its design (`prim/formula.h`, `Point`). The step adds the proof: `tests/far_from_origin_test.cpp`,
> 2,000 seeded points per part, the part at the origin against the same part 2,000 mm away along x,
> y and z.
>
> | Moved how | Parts | Points | Outside the bound (66) | Unlike the origin (67) | Another face, equally near |
> |---|---|---|---|---|---|
> | Written there: every point of the STEP text shifted | 8 solids: planes, quadrics, a torus, B-spline edges, freeform faces | 16,000 | 0 | 0 | 81, each found there by the reference |
> | Placed: a `Transform` above it | the same 8, and 3 assemblies | 22,000 | 0 | 0 | 0 |
> | Placed | 4 designs | 8,000 | 0 | 0 | 68, each found there |
>
> - **Mark 68, the widening.** Wherever the GPU answers, its largest stated bound is the same at
>   the origin and at 2,000 mm, for every part: between 0.000034 and 0.00078 mm. The bricks and the
>   formulas work from their own centre. The float64 reference widens for a solid that is written
>   there, from between 7e-13 and 3e-12 mm to 8e-11 mm, and so it does for a design, whose faces are
>   worked out where it stands. For a placed solid it does not (1.6e-12 to 1.7e-12 mm). Two solids
>   have larger bounds for other reasons, the same at both places: 0.00003 mm where a B-spline edge
>   is fitted, and bound-only answers near one freeform face. The terms in the code:
>   `64 * 2.3e-16 * (1 + reach)` and `64 * 2.3e-16 * norm(p)` in the reference
>   (`src/brep/face_set_build.cpp`, `face_set.cpp`), and
>   `10 * far * (orthonormality_error + 4e-16)` for a placed solid on the GPU
>
> *… 210 more lines in the source.*

Open in VS Code: [docs/reports/STEPS_1_TO_7.md:1](vscode://file/C:/Users/3agamawy/fieldgeom/docs/reports/STEPS_1_TO_7.md:1)
<!-- context:end -->

## Connections
- [[1. The provenance record built on 2026-12-10]] - `contains` [EXTRACTED]
- [[2. Float32 and a part far from the origin checked on 2026-12-10]] - `contains` [EXTRACTED]
- [[20, first part. Shapes written in Python built on 2026-12-10]] - `contains` [EXTRACTED]
- [[3. Directed rounding behind one trait, and a Linux build built on 2026-12-10]] - `contains` [EXTRACTED]
- [[4. Primitives without a seam checked and fixed on 2026-12-10]] - `contains` [EXTRACTED]
- [[5. The shape file, version 1, frozen built on 2026-12-10]] - `contains` [EXTRACTED]
- [[6. The field apart from process data and motion built on 2026-12-10]] - `contains` [EXTRACTED]
- [[7. Onboarding built on 2026-12-10]] - `contains` [EXTRACTED]
- [[Both compilers, on the final tree 2026-12-11]] - `contains` [EXTRACTED]
- [[Every file changed or added in these steps]] - `contains` [EXTRACTED]
- [[What waits for the owner at GATE 1]] - `contains` [EXTRACTED]
- [[reportsSTEPS_1_TO_7]] - `contains` [EXTRACTED]

#graphify/document #graphify/EXTRACTED #community/Community_143
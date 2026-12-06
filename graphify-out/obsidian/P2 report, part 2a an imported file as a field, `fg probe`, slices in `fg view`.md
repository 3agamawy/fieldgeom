---
source_file: "docs/reports/P2.md"
type: "document"
community: "Web Stack Licences"
location: "L1"
tags:
  - graphify/document
  - graphify/EXTRACTED
  - community/Web_Stack_Licences
---

# P2 report, part 2a: an imported file as a field, `fg probe`, slices in `fg view`

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[reportsP2|docs/reports/P2.md]]
> **P2 report, part 2a: an imported file as a field, `fg probe`, slices in `fg view`**
>
> Date: 2026-12-05. Branch `plan/early-viewer-gate`. Every number below was measured on that day on
> this machine (Windows 10, MSVC and clang-cl, RelWithDebInfo), at the full test tier unless a line
> says otherwise. Criteria are those of `specs/P2.md`. Real files were available: 96 public files
> under `samples/` (33 NIST, 58 SolidCraft, 4 STEPcode, 1 of our own). Your own files were run as
> well, and nothing about them is written here (`DECISIONS.md`, U16).
>
> Part 2b (the shape file, criteria 23 and 24) is at the end of this report. Part 2c (the feature
> layer, 25 to 29) follows and is added when it is done.
>
> **What exists**
>
> - **The field of an imported solid** (`src/brep`, `src/prim`): exact distance to planes, cylinders,
>   cones, spheres and tori trimmed by lines, circles and ellipses, with the sign, the nearest face,
>   the closest point and an error bound.
> - **The field of a file** (`fg::api::Scene`): one graph for the whole import. Assemblies are placed,
>   and a part used many times is stored once.
> - **Jobs** (`fg::api::Engine`, interface 0.2.0): loading and evaluating a batch run as jobs with
>   progress and cancel, on any number of threads.
> - **Queries** (`fg::query`): probe, closest point, slice.
> - **`fg probe <file> <x> <y> <z>`** and `--points <file>`, as text or JSON.
> - **Slices in `fg view`**: planes through the field, drawn in the 3D view with four layers
>   (distance with contour lines, nearest face, error bound, status) and a read-out under the pointer.
>
> **Pass criteria**
>
> | # | Criterion | Result |
> |---|---|---|
> | 1 | Interval operations enclose | pass |
> | 2 | Primitive kernels | pass |
> | 3 | Lower bound never violated | pass |
> | 4 | Declared classes are true | pass |
> | 5 | Booleans and offsets | pass |
> | 6 | Witness check | pass. Of 20,000 points in random scenes 15,525 are certified and 4,475 bound-only |
> | 7 | Sign equals the twin's | pass: 15 models, 100,000 points each, 0 disagreements. On the wedge 26,728 of them get the sign from rays |
> | 8 | Distance against closed forms | pass, on the 9 models whose twin is one primitive |
> | 9 | Distance against brute force | pass on all 15 |
> | 10 | The bound is small (target 1 nm) | pass: largest bound 1.87e-12 mm. The target, 1 nm, is 1e-6 mm |
> | 11 | In-trim test against the slow method | pass: 0 disagreements. Between 0 and 106 points per model were too close to a boundary for the slow method and were left out |
> | 12 | Face and occurrence identity | pass: the nearest face wherever the test can tell (between 2,480 and 100,000 points per model, none on the wedge and the sphere cap), and 37,391 occurrences in each assembly file |
> | 13 | Special positions | pass |
> | 14 | Fallback to rays | pass: 100,000 points at the fold of the wedge, 78,372 signed by rays, 0 wrong. Rays against the normal rule: about 20,000 points per model, 0 disagreements, 0 without an answer |
> | 15 | File tolerance | pass: curves moved 0.003 mm are measured as 0.003 mm and give a bound of 0.006 mm, which holds |
> | 16 | Bound-only faces | pass: with two faces of the bracket as boxes 59,107 of 100,000 points stay certified and 40,893 are unknown. With a B-spline face: 78,883 and 21,117. No certified result is wrong |
> | 17 | Hierarchy changes nothing | pass, bit for bit |
> | 18 | Assemblies | pass on all three ways a file can place parts: of 40,000 points 37,391 are clear of contacts and certified, 2,609 are at contacts and bound-only, 0 unknown. Widest certified bound 3.55e-12 mm |
> | 19 | Python equals C++ | **not built.** `COST_PLAN.md` leaves the bindings out of step 2 |
> | 20 | Determinism | pass: for 20 models the digest of 1,500 samples and 94 closest points is the same on two runs, with 1 and 4 threads, and from MSVC and clang-cl (`tests/data/determinism/field.txt`). A batch through the engine is also the same with 1, 2 and 5 threads |
> | 21 | Build | pass: MSVC and clang-cl without warnings, 306 of 306 tests on each at the full tier (339 s and 302 s), format check clean |
> | 22 | Real files | pass: 0 disagreements between the sign and the ray count. The table below |
>
> **Real files (criterion 22)**
>
> Per solid that is closed and bounded, 2,000 seeded points for the sign and, per file, 4,000 for the
> shares.
>
> | Folder | Files | Solids (with an answer, all faces exact) | Sign compared | Disagree | Certified | Bound-only | Unknown | Widest certified bound |
> |---|---|---|---|---|---|---|---|---|
> | nist | 33 | 32 (32, 11) | 44,956 | 0 | 71.8% | 0.0% | 28.2% | 0.0425 mm |
>
> *… 58 more lines in the source.*

Open in VS Code: [docs/reports/P2.md:1](vscode://file/C:/Users/3agamawy/fieldgeom/docs/reports/P2.md:1)
<!-- context:end -->

## Connections
- [[Pass criteria]] - `contains` [EXTRACTED]
- [[Real files (criterion 22)]] - `contains` [EXTRACTED]
- [[Reported without a gate]] - `contains` [EXTRACTED]
- [[Seeds]] - `contains` [EXTRACTED]
- [[What exists]] - `contains` [EXTRACTED]
- [[Where the tests are weaker than the spec asked, and what is not built]] - `contains` [EXTRACTED]
- [[reportsP2]] - `contains` [EXTRACTED]

#graphify/document #graphify/EXTRACTED #community/Web_Stack_Licences
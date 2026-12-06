---
source_file: "docs/reports/P2.md"
type: "concept"
community: "Product Readiness and Identity"
location: "L26"
tags:
  - graphify/concept
  - graphify/EXTRACTED
  - community/Product_Readiness_and_Identity
---

# Part 2a: criteria 1 to 18 and 20 to 22 pass; 306 of 306 tests on each compiler at the full tier

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[reportsP2|docs/reports/P2.md]] › P2 report, part 2a: an imported file as a field, `fg probe`, slices in `fg view`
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

Open in VS Code: [docs/reports/P2.md:26](vscode://file/C:/Users/3agamawy/fieldgeom/docs/reports/P2.md:26)
<!-- context:end -->

## Connections
- [[P2 pass criteria (22 checks)]] - `references` [EXTRACTED]

#graphify/concept #graphify/EXTRACTED #community/Product_Readiness_and_Identity
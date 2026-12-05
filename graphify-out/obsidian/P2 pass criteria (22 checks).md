---
source_file: "docs/specs/P2.md"
type: "concept"
community: "P2 Pass Criteria"
location: "L123"
tags:
  - graphify/concept
  - graphify/EXTRACTED
  - community/P2_Pass_Criteria
---

# P2 pass criteria (22 checks)

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[specsP2|docs/specs/P2.md]] › P2 specification: B-rep to field, CPU float64 reference
> **8. Proposed pass criteria**
>
> **What is being decided:** whether these checks are the right definition of "the field of an
> imported part is correct and its bounds are honest". **If you say yes,** P2 is built until all pass
> and the P2 report shows each with its measured result. **If you say no,** tell me what to change.
>
> Counts and spacings below are proposals. They will be fixed, with measured run times, when the
> tests are written, and never reduced below what is stated here without telling you.
>
> Foundation:
>
> | # | Criterion | In plain language | Pass |
> |---|---|---|---|
> | 1 | Interval operations enclose | the arithmetic that all bounds rest on never loses the true result | every operation checked against exact error-free computations: zero failures |
> | 2 | Primitive kernels | each primitive's distance, gradient, closest point and range are right | hand-computed values; gradient against finite differences; closest point on the surface at the stated distance; ranges contain all sampled values: zero failures |
> | 3 | Lower bound never violated | no field ever claims a point is farther from the surface than it is | at least 100 random Boolean scenes with at least 200 points each, against brute force: zero violations |
> | 4 | Declared classes are true | where a node says "exact", it is, and the classifier never says "exact" where it is not | exact sides within the sampling step of brute force; the known crease case is declared a lower bound: zero failures |
> | 5 | Booleans and offsets | union, intersection, difference and complement behave as set operations; invalid offsets are refused | zero failures |
> | 6 | Witness check | a result marked "certified" really is the distance | every certified result within its bound of brute force: zero failures. Reported as well: what share of results is certified |
>
> Imported solids:
>
> | # | Criterion | In plain language | Pass |
> |---|---|---|---|
> | 7 | Sign | inside and outside are never confused | at least 100,000 points per model: the sign equals the Boolean twin's wherever `abs(value) > error_bound`: zero disagreements |
> | 8 | Distance against closed forms | for the simple shapes the distance equals the textbook formula | box, cylinder, sphere, torus: difference within the two reported bounds at every point: zero failures |
> | 9 | Distance against brute force | the distance is never too large and is as tight as the reference can tell | every model: `abs(value)` at most the brute-force upper bound, and within the sample spacing of it: zero failures |
> | 10 | The bound is small | "certified" must mean something | on the test models, which have exact geometry, the largest reported error bound is at most 1 nm. **This figure is a target until measured** |
> | 11 | In-trim test | a surface point is assigned to the right side of a face boundary | random points on every face, compared with the slow method outside the undecided band: zero disagreements |
> | 12 | Face and instance identity | the face reported is the nearest face | equal to the brute-force nearest face wherever nearest and second nearest differ by more than the sampling margin; occurrence ids correct in the assembly: zero failures |
> | 13 | Special positions and features | points on axes, centres, the apex, faces, edges and vertices do not break anything | every promise holds at these points: zero failures |
> | 14 | Fallback | where the normal rule cannot decide, the sign is still right | the cylinder-on-slab model: sign equals the Boolean twin's: zero disagreements. On every model, ray parity agrees with the normal rule on random points |
> | 15 | File tolerance | a file whose curves are off its surfaces gets a larger bound, and the bound holds | the measured tolerance equals the constructed displacement within rounding, and every result on the perturbed models satisfies its promise against a brute-force reference of the same model: zero failures |
> | 16 | Bound-only faces | an unsupported face never produces a confident wrong answer | far from the face: certified and equal to the full model. Near it: status unknown. No certified result differs from the full model beyond its bound |
> | 17 | Hierarchy | the search structure changes nothing | value, gradient, patch id and status identical, bit for bit, with the face hierarchy and with exhaustive search |
> | 18 | Assemblies | parts are placed correctly and contacts are reported honestly | outside points: certified and equal to brute force. Contact regions: bound-only. Zero certified results outside their bound |
>
> Whole item:
>
> | # | Criterion | In plain language | Pass |
> |---|---|---|---|
> | 19 | Python equals C++ | the bindings add nothing and lose nothing | the same batch gives bit-identical numbers through both |
> | 20 | Determinism | same input, same output | bit-identical across runs, thread counts, and the two compilers |
> | 21 | Build | clean on both compilers | MSVC and clang-cl build without warnings and pass every test |
> | 22 | Real files | it works on real exporter output | for every file in `samples/`: the sign by the normal rule agrees with ray parity on random points away from bound-only faces, and the share of certified, bound-only and unknown results is reported. **If no real file is available, the report says so in its first line** |
>
> Reported without a gate: evaluation time per point for the bracket and for the assembly, and
> memory.
>
> The P2 report will state every measured number and every seed, and list what could not be
> verified.

Open in VS Code: [docs/specs/P2.md:123](vscode://file/C:/Users/3agamawy/fieldgeom/docs/specs/P2.md:123)
<!-- context:end -->

## Connections
- [[P2 criteria 1 to 6 (foundation) intervals enclose, kernels, lower bound, declared classes, Booleans and offsets, witness check]] - `references` [EXTRACTED]
- [[P2 criteria 13 and 14 special positions, and the fallback]] - `references` [EXTRACTED]
- [[P2 criteria 20 and 21 determinism, and a clean build on both compilers]] - `references` [EXTRACTED]
- [[P2 criteria 8 and 9 distance against closed forms and against brute force]] - `references` [EXTRACTED]
- [[P2 criterion 10 the largest error bound on the test models is at most 1 nm (a target until measured)]] - `references` [EXTRACTED]
- [[P2 criterion 11 the in-trim test against the slow method]] - `references` [EXTRACTED]
- [[P2 criterion 12 face and instance identity equals the brute-force nearest face]] - `references` [EXTRACTED]
- [[P2 criterion 15 file tolerance, the bound holds on perturbed models]] - `references` [EXTRACTED]
- [[P2 criterion 16 bound-only faces never give a confident wrong answer]] - `references` [EXTRACTED]
- [[P2 criterion 17 the hierarchy changes nothing, bit for bit]] - `references` [EXTRACTED]
- [[P2 criterion 18 assemblies, with contacts reported as bound-only]] - `references` [EXTRACTED]
- [[P2 criterion 19 Python equals C++ bit for bit]] - `references` [EXTRACTED]
- [[P2 criterion 22 on real files the normal rule agrees with ray parity]] - `references` [EXTRACTED]
- [[P2 criterion 7 the sign equals the Boolean twin's at 100,000 points per model]] - `references` [EXTRACTED]
- [[P2 tests by module]] - `references` [EXTRACTED]
- [[Slimmed P2 criteria 1 to 18 and 22, no Python bindings]] - `references` [EXTRACTED]
- [[specsP2]] - `references` [EXTRACTED]

#graphify/concept #graphify/EXTRACTED #community/P2_Pass_Criteria
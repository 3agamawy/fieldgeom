---
source_file: "docs/specs/P2.md"
type: "concept"
community: "Face-Set Leaf and Numerics"
location: "L134"
tags:
  - graphify/concept
  - graphify/INFERRED
  - community/Face-Set_Leaf_and_Numerics
---

# P2 criteria 1 to 6 (foundation): intervals enclose, kernels, lower bound, declared classes, Booleans and offsets, witness check

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[specsP2|docs/specs/P2.md]] › P2 specification: B-rep to field, CPU float64 reference › 8. Proposed pass criteria
> | # | Criterion | In plain language | Pass |
> |---|---|---|---|
> | 1 | Interval operations enclose | the arithmetic that all bounds rest on never loses the true result | every operation checked against exact error-free computations: zero failures |
> | 2 | Primitive kernels | each primitive's distance, gradient, closest point and range are right | hand-computed values; gradient against finite differences; closest point on the surface at the stated distance; ranges contain all sampled values: zero failures |
> | 3 | Lower bound never violated | no field ever claims a point is farther from the surface than it is | at least 100 random Boolean scenes with at least 200 points each, against brute force: zero violations |
> | 4 | Declared classes are true | where a node says "exact", it is, and the classifier never says "exact" where it is not | exact sides within the sampling step of brute force; the known crease case is declared a lower bound: zero failures |
> | 5 | Booleans and offsets | union, intersection, difference and complement behave as set operations; invalid offsets are refused | zero failures |
> | 6 | Witness check | a result marked "certified" really is the distance | every certified result within its bound of brute force: zero failures. Reported as well: what share of results is certified |

Open in VS Code: [docs/specs/P2.md:134](vscode://file/C:/Users/3agamawy/fieldgeom/docs/specs/P2.md:134)
<!-- context:end -->

## Connections
- [[Composition rules for distance classes union, intersection, difference, offset, sweep]] - `references` [INFERRED]
- [[N3 intervals round outward with nextafter; the rounding mode is never changed]] - `references` [INFERRED]
- [[P2 pass criteria (22 checks)]] - `references` [EXTRACTED]
- [[The witness check a bound becomes a certified distance when the siblings are tested at the closest point]] - `references` [INFERRED]

#graphify/concept #graphify/INFERRED #community/Face-Set_Leaf_and_Numerics
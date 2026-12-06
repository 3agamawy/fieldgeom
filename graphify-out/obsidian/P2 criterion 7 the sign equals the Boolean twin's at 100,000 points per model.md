---
source_file: "docs/specs/P2.md"
type: "concept"
community: "Assembly Representation Mapping"
location: "L147"
tags:
  - graphify/concept
  - graphify/EXTRACTED
  - community/Assembly_Representation_Mapping
---

# P2 criterion 7: the sign equals the Boolean twin's at 100,000 points per model

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[specsP2|docs/specs/P2.md]] › P2 specification: B-rep to field, CPU float64 reference › 8. Proposed pass criteria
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

Open in VS Code: [docs/specs/P2.md:147](vscode://file/C:/Users/3agamawy/fieldgeom/docs/specs/P2.md:147)

Groups it belongs to:

- P2 results are checked against independent references, never against the same code: with [[Five independent references Boolean twin, closed forms, brute force, slow in-trim, ray parity]], [[P2 criteria 8 and 9 distance against closed forms and against brute force]], [[P2 criterion 11 the in-trim test against the slow method]], [[P2 criteria 13 and 14 special positions, and the fallback]]
<!-- context:end -->

## Connections
- [[Five independent references Boolean twin, closed forms, brute force, slow in-trim, ray parity]] - `references` [EXTRACTED]
- [[P2 pass criteria (22 checks)]] - `references` [EXTRACTED]

#graphify/concept #graphify/EXTRACTED #community/Assembly_Representation_Mapping
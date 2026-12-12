---
source_file: "docs/specs/P2.md"
type: "concept"
community: "Community 422"
location: "L287"
tags:
  - graphify/concept
  - graphify/EXTRACTED
  - community/Community_422
---

# P2 criterion 34, refusals: a negative weight, decreasing knots, a degree above the limit or missing data leave the faces bound-only with the reason named

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[specsP2|docs/specs/P2.md]] › P2 specification: B-rep to field, CPU float64 reference › 12. Pass criteria for part 2d
> | # | Criterion | In plain language | Pass |
> |---|---|---|---|
> | 34 | Refusals | what the kernel does not take is said | fixtures with a negative weight, with decreasing knots, with a degree above the limit, and with a curve that has no data: each leaves its faces bound-only with a diagnostic that names the reason, and nothing near them is answered wrongly (criterion 16 again) |

Open in VS Code: [docs/specs/P2.md:287](vscode://file/C:/Users/3agamawy/fieldgeom/docs/specs/P2.md:287)
<!-- context:end -->

## Connections
- [[Criterion 34 passes four spoiled files leave two faces bound-only with the reason named; on a flat face a curve without sound numbers leaves the whole solid unanswered]] - `references` [EXTRACTED]
- [[E3 a B-spline curve is evaluated up to degree 16; above it, or with a weight that is not positive, a decreasing knot or missing data, the edge is refused with its own reason]] - `references` [EXTRACTED]
- [[E7 a refused curve with sound numbers is boxed by its control points and its faces answer bound-only; one without has no box, and on a plane, cylinder or cone the whole solid is left unanswered]] - `references` [EXTRACTED]
- [[Pass criteria 30 to 35 for part 2d, confirmed on 2026-12-06]] - `references` [EXTRACTED]

#graphify/concept #graphify/EXTRACTED #community/Community_422
---
source_file: "docs/specs/P2.md"
type: "concept"
community: "Community 356"
location: "L284"
tags:
  - graphify/concept
  - graphify/EXTRACTED
  - community/Community_356
---

# P2 criterion 31, in-trim: a surface point is on the right side of such an edge; "cannot tell" is allowed, a confident wrong answer fails

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[specsP2|docs/specs/P2.md]] › P2 specification: B-rep to field, CPU float64 reference › 12. Pass criteria for part 2d
> | # | Criterion | In plain language | Pass |
> |---|---|---|---|
> | 31 | In-trim | a point of a surface is on the right side of such an edge | on test faces of each of the five surfaces, bounded by such edges: the answer agrees with a slow point-in-outline test at 100,000 seeded points. "Cannot tell" is allowed and its share is reported. A confident wrong answer is a failure |

Open in VS Code: [docs/specs/P2.md:284](vscode://file/C:/Users/3agamawy/fieldgeom/docs/specs/P2.md:284)
<!-- context:end -->

## Connections
- [[Criterion 31 passes 269,621 points on the faces of 20 models, no confident wrong answer, 0 cannot tell]] - `references` [EXTRACTED]
- [[E4 a crossing of a path with such an edge counts only when it is certain (one simple root strictly inside a piece); the rest is settled by the ends of the stretch or the path answers cannot tell]] - `references` [EXTRACTED]
- [[Pass criteria 30 to 35 for part 2d, confirmed on 2026-12-06]] - `references` [EXTRACTED]

#graphify/concept #graphify/EXTRACTED #community/Community_356
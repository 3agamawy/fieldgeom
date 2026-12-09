---
source_file: "docs/reports/P2.md"
type: "concept"
community: "Community 347"
location: "L418"
tags:
  - graphify/concept
  - graphify/EXTRACTED
  - community/Community_347
---

# Two defects found by the public files in part 2d, each fixed with a test: a vertex just before a closed curve's seam read as its start, and small torus patches left unevaluated

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[reportsP2|docs/reports/P2.md]] › Part 2d: edges on B-spline curves, hyperbolas and parabolas
> **Two defects found by the public files, each fixed with a test**
>
> 1. **A vertex just before the seam of a closed B-spline curve was read as its start.** Both edges
>    of a rim became the whole curve, and 31 points of one SolidCraft regression file had the wrong
>    side. `DECISIONS.md`, E9; our own fixture `sphere_bands_split_at_seam.stp`.
> 2. **Small torus patches stayed unevaluated**: 10 faces of rounded edges in four NIST files.
>    `DECISIONS.md`, E13; our own fixture `torus_piece.stp`.
>

Open in VS Code: [docs/reports/P2.md:418](vscode://file/C:/Users/3agamawy/fieldgeom/docs/reports/P2.md:418)
<!-- context:end -->

## Connections
- [[E13 on a torus the probes are twelve fixed places and a short step to either side of the middle of every edge; found by four public NIST files where 10 small patches stayed unevaluated]] - `references` [EXTRACTED]
- [[E9 the parameter of a vertex on a closed B-spline curve is searched from every low point of a coarse sampling, not from the first; found by a public regression file (31 points with the wrong side)]] - `references` [EXTRACTED]

#graphify/concept #graphify/EXTRACTED #community/Community_347
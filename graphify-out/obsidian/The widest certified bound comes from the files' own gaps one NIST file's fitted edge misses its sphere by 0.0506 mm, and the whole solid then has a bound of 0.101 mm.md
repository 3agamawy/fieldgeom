---
source_file: "docs/reports/P2.md"
type: "concept"
community: "Community 422"
location: "L431"
tags:
  - graphify/concept
  - graphify/EXTRACTED
  - community/Community_422
---

# The widest certified bound comes from the files' own gaps: one NIST file's fitted edge misses its sphere by 0.0506 mm, and the whole solid then has a bound of 0.101 mm

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[reportsP2|docs/reports/P2.md]] › Part 2d: edges on B-spline curves, hyperbolas and parabolas › Reported without a gate
> - **The widest certified bound comes from the files' own gaps.** In one NIST file a fitted edge
>   curve misses its sphere by 0.0506 mm where the file states 0.005 mm. An independent
>   recomputation from the file's numbers gave 0.050624 mm. The whole solid then has a bound of
>   0.101 mm, because a solid has one tolerance (`DECISIONS.md`, E11). The SolidCraft folder holds
>   regression files built with gaps on purpose, one of them with a 0.3 mm step.

Open in VS Code: [docs/reports/P2.md:431](vscode://file/C:/Users/3agamawy/fieldgeom/docs/reports/P2.md:431)
<!-- context:end -->

## Connections
- [[E11 the tolerance of a solid stays one number; one fitted edge that misses its surface by 0.05 mm widens the bound of the whole solid to about 0.1 mm; a tolerance for each edge is not built]] - `references` [EXTRACTED]

#graphify/concept #graphify/EXTRACTED #community/Community_422
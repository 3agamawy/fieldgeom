---
source_file: "docs/specs/P2.md"
type: "concept"
community: "Community 120"
location: "L283"
tags:
  - graphify/concept
  - graphify/EXTRACTED
  - community/Community_120
---

# P2 criterion 30, the curve kernel: the nearest point of such a curve and its crossings with a plane are enclosed, at 100,000 seeded points against a slow dense search

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[specsP2|docs/specs/P2.md]] › P2 specification: B-rep to field, CPU float64 reference › 12. Pass criteria for part 2d
> | # | Criterion | In plain language | Pass |
> |---|---|---|---|
> | 30 | The curve kernel | the nearest point of such a curve, and where it passes through a plane, are enclosed | random B-spline curves of degree 1 to 11, with and without weights, and random arcs of hyperbolas and parabolas: at 100,000 seeded points the stated distance interval contains the distance found by a slow dense search, every time. With random planes: wherever the kernel says a crossing  …

Open in VS Code: [docs/specs/P2.md:283](vscode://file/C:/Users/3agamawy/fieldgeom/docs/specs/P2.md:283)
<!-- context:end -->

## Connections
- [[Criterion 30 passes on both compilers with the same numbers 100,000 points on 1,000 curves, widest distance interval 1.24e-9 mm; 104,072 certain crossings, 20.45% of planes with a place left unsure]] - `references` [EXTRACTED]
- [[Pass criteria 30 to 35 for part 2d, confirmed on 2026-12-06]] - `references` [EXTRACTED]

#graphify/concept #graphify/EXTRACTED #community/Community_120
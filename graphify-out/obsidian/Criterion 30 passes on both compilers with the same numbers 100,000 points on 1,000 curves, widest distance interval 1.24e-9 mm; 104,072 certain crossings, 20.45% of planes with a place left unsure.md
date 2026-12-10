---
source_file: "docs/reports/P2.md"
type: "concept"
community: "Community 356"
location: "L351"
tags:
  - graphify/concept
  - graphify/EXTRACTED
  - community/Community_356
---

# Criterion 30 passes on both compilers with the same numbers: 100,000 points on 1,000 curves, widest distance interval 1.24e-9 mm; 104,072 certain crossings, 20.45% of planes with a place left unsure

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[reportsP2|docs/reports/P2.md]] › Part 2d: edges on B-spline curves, hyperbolas and parabolas › Pass criteria
> **Criterion 30.** 1,000 seeded curves: B-spline curves of degree 1 to 11 with and without weights,
> and arcs of hyperbolas and parabolas. At 100,000 points the distance interval contained the
> distance of a slow dense search every time. The nearest point was strictly inside the curve
> 78,212 times and certainly at an end 21,746 times. The widest interval was 1.24e-9 mm, on a
> rational curve of degree 11. With 100,000 planes: 104,072 crossings were called certain, each
> showed its sign change in the dense sampling, and the widest was placed within 4.25e-8 mm. On
> 20,454 planes (20.45%) at least one place was left unsure, and there the parity of all crossings
> equalled the parity the two ends give.

Open in VS Code: [docs/reports/P2.md:351](vscode://file/C:/Users/3agamawy/fieldgeom/docs/reports/P2.md:351)
<!-- context:end -->

## Connections
- [[P2 criterion 30, the curve kernel the nearest point of such a curve and its crossings with a plane are enclosed, at 100,000 seeded points against a slow dense search]] - `references` [EXTRACTED]
- [[bezier_test.cpp]] - `references` [INFERRED]

#graphify/concept #graphify/EXTRACTED #community/Community_356
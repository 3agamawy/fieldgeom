---
source_file: "docs/reports/P1.md"
type: "concept"
community: "Format Sources and Process"
location: "L35"
tags:
  - graphify/concept
  - graphify/EXTRACTED
  - community/Format_Sources_and_Process
---

# The public files (33 NIST, 4 STEPcode): 42 solids, all closed; 7,987 faces; 19,265 edges; every edge drawn

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[reportsP1|docs/reports/P1.md]] › P1 report: STEP reader, `fg inspect`, `fg view`
> **The public files (33 NIST, 4 STEPcode)**
>
> - 42 solids, all closed. 7,987 faces, 19,265 edges. Every edge was drawn: 0 left out.
> - Faces: 46.8% cylinder, 30.3% plane, 11.6% cone, 4.6% torus, 3.9% sphere, 2.9% B-spline.
> - Edges: 50.9% line, 38.7% circle, 9.2% B-spline, 1.2% ellipse.
> - 1,478 faces (18.5%) are not exact yet: on a B-spline surface or bounded by a B-spline edge.
>   22 of the 37 files have such edges. In two files they are the majority: `dm1-id-214.stp` (all 24
>   faces) and `as1-oc-214.stp` (28 of 53), where the exporter wrote cylinders as B-splines.
> - Views: 6 loaded fully, 30 partly, 1 has no solid (`nist_ftc_08_asme1_ap242-e1-tg.stp` holds
>   tessellated geometry only; the index calls it "no solid" since 2026-12-04 and called it "failed"
>   before). "Partly" means the solid is complete and other content was reported
>   and not converted: tessellated annotation geometry, sets of curves, surface models, supplemental
>   geometry. The index page names it per file.
> - One reader fault was found on these files and fixed: a saved view that shows the part through a
>   mapped item was read as an assembly placement.
>

Open in VS Code: [docs/reports/P1.md:35](vscode://file/C:/Users/3agamawy/fieldgeom/docs/reports/P1.md:35)
<!-- context:end -->

## Connections
- [[1,478 faces (18.5%) are not exact yet on a B-spline surface or bounded by a B-spline edge]] - `references` [EXTRACTED]
- [[Faces 46.8% cylinder, 30.3% plane, 11.6% cone, 4.6% torus, 3.9% sphere, 2.9% B-spline. Edges 50.9% line, 38.7% circle, 9.2% B-spline]] - `references` [EXTRACTED]
- [[Measured in December 2026 184 tests pass on both compilers; 37 public files load with 0 errors and 2,606 warnings]] - `semantically_similar_to` [INFERRED]
- [[One reader fault was found on the real files and fixed a saved view was read as an assembly placement]] - `references` [EXTRACTED]
- [[Process P9 the public sample files are 33 NIST PMI test cases and files from the implementor forum's test rounds]] - `references` [INFERRED]
- [[Views of the public files 6 loaded fully, 30 partly, 1 has no solid (tessellated geometry only)]] - `references` [EXTRACTED]
- [[reportsP1]] - `references` [EXTRACTED]

#graphify/concept #graphify/EXTRACTED #community/Format_Sources_and_Process
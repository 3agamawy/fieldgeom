---
source_file: "docs/reports/P1.md"
type: "concept"
community: "Fixture Part Writers"
location: "L51"
tags:
  - graphify/concept
  - graphify/INFERRED
  - community/Fixture_Part_Writers
---

# Not verified, and known limits: no independent reader, implied knots, chord-tolerance drawing, boxes hold vertices and edges only

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[reportsP1|docs/reports/P1.md]] › P1 report: STEP reader, `fg inspect`, `fg view`
> **Not verified, and known limits**
>
> - No independent reader checked these results. Shapes and sizes of the real files were looked at in
>   the view (three files by me); the numbers in them have no second source yet.
> - The implied knots of uniform, quasi-uniform and Bezier curves follow my reading of the format: the
>   public schema files do not contain the rule. 31 such curves occur in the samples (one file).
> - B-spline edges are drawn and measured within a chord tolerance that is checked at three places per
>   piece: a measurement, not a proof. Degree above 32 is not drawn (none occurred).
> - A bounding box holds vertices and edges only. Where a sphere, a torus or a freeform face bulges
>   beyond its edges the box is too small; the report counts those faces.
> - B-spline surfaces are not read: gaps along them are not measured (the report counts the uses).
> - Placements by `CARTESIAN_TRANSFORMATION_OPERATOR` are reported, not applied (none occurred).
> - The reader runs on one thread. File paths with characters outside ASCII are untested on Windows.
> - The view was checked in headless Edge only (page status and screenshots), not in other browsers.

Open in VS Code: [docs/reports/P1.md:51](vscode://file/C:/Users/3agamawy/fieldgeom/docs/reports/P1.md:51)
<!-- context:end -->

## Connections
- [[A5 an independent check against Open CASCADE, in tests only Recommendation yes]] - `conceptually_related_to` [INFERRED]
- [[R5 bounding boxes hold vertices and edges; faces that can bulge beyond their edges are counted, not guessed]] - `references` [INFERRED]
- [[Unverified the rule for the implied knots of uniform, quasi-uniform and Bezier B-spline curves]] - `references` [INFERRED]
- [[reportsP1]] - `references` [EXTRACTED]

#graphify/concept #graphify/INFERRED #community/Fixture_Part_Writers
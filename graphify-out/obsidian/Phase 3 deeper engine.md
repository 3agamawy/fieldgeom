---
source_file: "docs/ROADMAP.md"
type: "document"
community: "Community 292"
location: "L1241"
tags:
  - graphify/document
  - graphify/EXTRACTED
  - community/Community_292
---

# Phase 3: deeper engine

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[ROADMAP|docs/ROADMAP.md]] › Roadmap: every phase and step of the plan
> **Phase 3: deeper engine**
>
> Nothing of it is started. By the brief its steps run in the order M4, M5, M6, M7. The three steps
> added on 2026-12-10 stand where they are needed: #18 and #19 before M5, the rest of #20 with M7. The first part of #20 runs in Phase 1, after #5
> (U40).
>
> **M4. Continuous 5-axis swept volumes**
>
> - **Planned / Roadmap (Modelled, not yet measured):** sweeps of a tool that moves in five axes at
>   once, with alternative sweep methods behind the sweep interface (SVSDF, spacetime continuation, a
>   conservative depth buffer), validated at high resolution.
>
> **#18. Interval-valued gradients for topological certification**
>
> - **Goes with:** M5, which it comes before.
> - **Planned / Roadmap (Modelled, not yet measured):** forward differentiation of first order on
>   intervals, over the bricks that hold the surface. Where `0` is not in `grad f([X])`, Snyder's
>   test, the surface in that box is smooth and has one sheet. This certifies that there is no
>   hidden pinch in a thin wall, no missed small tunnel and no offset contour that crosses itself.
> - **Implemented & Measured:** ranges of the value over a box are built
>   ([[docsARCHITECTURE|ARCHITECTURE.md]], section 6.3). Gradients are point values. Another kind of
>   check exists: a solid is searched for a surface that passes through itself as it is read. Over
>   the 1,595 public files it finds 10 solids, all coil springs whose coils overlap
>   ([[reportsP6|reports/P6.md]], item 4).
> - **Note (ours):** in a field of `min` and `max` the gradient jumps at every crease. The test
>   therefore applies inside one leaf, and creases are found by `Face ID` (#10).
>
> **#19. Exact Euclidean distance through Boolean cuts, by intersection-curve witnesses**
>
> - **Goes with:** M5 and M7, which it comes before.
> - **Planned / Roadmap (Modelled, not yet measured):** a cut `max(A, -B)` gives the true distance at
>   any radius `r > 0` and no longer only a lower bound. The nearest point on the curve where two
>   surfaces meet is found by a witness for each pair, or by a local projection onto both. Offsets,
>   the shells and blends of M7 and the constant-engagement fields of M5 then do not bulge next to
>   the rim of a cut.
> - **Implemented & Measured:** this exists for parts designed here that have no offset and hold no
>   STEP solid. The engine works out the faces, edges and corners of a design, and the exact distance
>   is the smallest over them ([[docsDECISIONS|DECISIONS.md]], U33, G32, G37). On four designs it is
>   exact at 6,000 of 6,000 test points, where the formula alone was exact at 4,412 to 5,938
>   ([[DESIGNS|reports/DESIGNS.md]]). With the formula asked first, getting a design ready
>   and 10,000 distances take 74 ms on the GPU, average of 8 designs, all of them exact
>   ([[RACE|reports/RACE.md]]). Elsewhere the answer is a lower bound and says so.
> - **What is left:** designs with an offset, designs that hold a STEP solid, and the general search
>   that the architecture plans as `Certify::Exact` ([[docsOPEN_QUESTIONS|OPEN_QUESTIONS.md]], B5,
>   B11).
>
> **M5. Curve tracing and 3D constant engagement**
>
> - **Planned / Roadmap (Modelled, not yet measured):** curves traced as the intersection of fields,
>   and toolpaths of constant engagement in 3D. The brief marks this step as a research risk.
>
> **M6. Accessibility and sequencing**
>
> - **Planned / Roadmap (Modelled, not yet measured):** what a tool can reach, and the order of
>   operations, measured against the PARC baseline.
>
> **M7. CAD modelling layer**
>
> - **Planned / Roadmap (Modelled, not yet measured):** parametric editing, sketches, blends, shell,
>   patterns, mass properties, meshing that keeps features, and the naming of faces that an edit
>
> *… 20 more lines in the source.*

Open in VS Code: [docs/ROADMAP.md:1241](vscode://file/C:/Users/3agamawy/fieldgeom/docs/ROADMAP.md:1241)
<!-- context:end -->

## Connections
- [[18. Interval-valued gradients for topological certification]] - `contains` [EXTRACTED]
- [[19. Exact Euclidean distance through Boolean cuts, by intersection-curve witnesses]] - `contains` [EXTRACTED]
- [[20, the rest. Composable Python layer geometry as code]] - `contains` [EXTRACTED]
- [[M4. Continuous 5-axis swept volumes]] - `contains` [EXTRACTED]
- [[M5. Curve tracing and 3D constant engagement]] - `contains` [EXTRACTED]
- [[M6. Accessibility and sequencing]] - `contains` [EXTRACTED]
- [[M7. CAD modelling layer]] - `contains` [EXTRACTED]
- [[Roadmap every phase and step of the plan]] - `contains` [EXTRACTED]

#graphify/document #graphify/EXTRACTED #community/Community_292
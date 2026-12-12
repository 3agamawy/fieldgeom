---
source_file: "docs/ROADMAP.md"
type: "document"
community: "Community 368"
location: "L1538"
tags:
  - graphify/document
  - graphify/EXTRACTED
  - community/Community_368
---

# Phase 4: the CAD/CAM product, built last

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[ROADMAP|docs/ROADMAP.md]] › Roadmap: every phase and step of the plan
> **Phase 4: the CAD/CAM product, built last**
>
> Plan only. Nothing of it starts before the owner approves [[docsPRODUCT_ROADMAP|PRODUCT_ROADMAP.md]],
> which breaks each step down (Q1.1 and so on) and is updated after Phase 3. The earlier phases only
> have to keep these steps possible, so that nothing has to be thrown away or redesigned. The order
> inside this phase is set when it is planned. #21 and #22 were added on 2026-12-10.
>
> **Q1. CAD application**
>
> - **Planned / Roadmap (Modelled, not yet measured):** sketcher, feature tree, parametric editing,
>   assemblies.
>
> **Q2. CAM application**
>
> - **Planned / Roadmap (Modelled, not yet measured):** setups and work coordinate systems, stock, a
>   tool library, operations (roughing, finishing, 3+2, continuous 5-axis), a simulation view,
>   machine models, and collision with machine and fixture.
>
> **Q3. Output: post-processors and G-code**
>
> - **Planned / Roadmap (Modelled, not yet measured):** post-processors and G-code for our own
>   controllers, with the emitted program simulated. The first test target is Mazak ISO on a
>   VARIAXIS 630-5X with an M640M control.
> - **Before it is planned:** driving our own controllers and 3D printers without G-code
>   ([[docsOPEN_QUESTIONS|OPEN_QUESTIONS.md]], C6).
>
> **Q4. Drawings and import**
>
> - **Planned / Roadmap (Modelled, not yet measured):** 2D drawings with views, sections and
>   dimensions, and the import of DWG, DXF and PDF.
>
> **Q5. Inspection (CMM)**
>
> - **Planned / Roadmap (Modelled, not yet measured):** inspection planning, probe paths and
>   deviation reports.
> - **Implemented & Measured:** a first piece exists in the viewer of P4: an STL scan is compared
>   with the part ([[reportsP4|reports/P4.md]], mark 47).
>
> **#21, the rest. Derivatives by parameter in integrals and fits: Reynolds transport boundary integrals**
>
> - **Goes with:** Q5 and Q2. Its first part, the derivative of a check by each named size, carried
>   forward through the tree, runs in Phase 2 after #34 (U58). What stays here is what needs more
>   than a point: boundary integrals and inverse fitting.
> - **Planned / Roadmap (Modelled, not yet measured):** derivatives with respect to the parameters
>   of a shape, `df / dtheta`, are carried separately from the gradient in space, `grad_x f`. They
>   drive the inverse fitting of Q5: the real diameter of a machined hole, a tool-wear offset or the
>   tilt of an axis, solved from a cloud of scan points. They also give boundary integrals on `f = 0`
>   by the Reynolds transport theorem, `d/dtheta` of `int g dV`, without the bias of a smoothed step,
>   for optimising mass, wall thickness and toolpaths.
> - **Implemented & Measured:** parameters have names and can be changed by command. 1,000 versions
>   of a design are evaluated in one call from Python ([[SIMULATE|reports/SIMULATE.md]]).
>   No derivative with respect to a parameter is computed.
> - **Draws on:** Fayolle and Maltsev 2025 ([[REFERENCES_1|REFERENCES.md]]), read on 2026-12-10. It
>   confirms that derivatives in space and derivatives by parameter are separate things. Three
>   points for this step: the paper uses POSITIVE inside, the opposite of ours. Its fit minimises the
>   squared value of the field, which is a distance only for a true distance function, so the
>   residual here would be the certified distance with its status. And in its example gradient
>   descent alone ended far from the data until another search had found the start, so this step
>   should also be tested from a start that is not close.
>
>
> *… 72 more lines in the source.*

Open in VS Code: [docs/ROADMAP.md:1538](vscode://file/C:/Users/3agamawy/fieldgeom/docs/ROADMAP.md:1538)
<!-- context:end -->

## Connections
- [[21, the rest. Derivatives by parameter in integrals and fits Reynolds transport boundary integrals]] - `contains` [EXTRACTED]
- [[22. Meshes with a certified tolerance, and selective analytic STEP export]] - `contains` [EXTRACTED]
- [[28. A code for each feature, on designs and on imported parts]] - `contains` [EXTRACTED]
- [[Q1. CAD application]] - `contains` [EXTRACTED]
- [[Q2. CAM application]] - `contains` [EXTRACTED]
- [[Q3. Output post-processors and G-code]] - `contains` [EXTRACTED]
- [[Q4. Drawings and import]] - `contains` [EXTRACTED]
- [[Q5. Inspection (CMM)]] - `contains` [EXTRACTED]
- [[Roadmap every phase and step of the plan]] - `contains` [EXTRACTED]

#graphify/document #graphify/EXTRACTED #community/Community_368
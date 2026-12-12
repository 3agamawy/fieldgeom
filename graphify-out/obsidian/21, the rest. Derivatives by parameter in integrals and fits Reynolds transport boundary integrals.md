---
source_file: "docs/ROADMAP.md"
type: "document"
community: "Community 368"
location: "L1576"
tags:
  - graphify/document
  - graphify/EXTRACTED
  - community/Community_368
---

# #21, the rest. Derivatives by parameter in integrals and fits: Reynolds transport boundary integrals

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[ROADMAP|docs/ROADMAP.md]] › Roadmap: every phase and step of the plan › Phase 4: the CAD/CAM product, built last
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

Open in VS Code: [docs/ROADMAP.md:1576](vscode://file/C:/Users/3agamawy/fieldgeom/docs/ROADMAP.md:1576)
<!-- context:end -->

## Connections
- [[Phase 4 the CADCAM product, built last]] - `contains` [EXTRACTED]

#graphify/document #graphify/EXTRACTED #community/Community_368
---
source_file: "docs/PROJECT_BRIEF.md"
type: "concept"
community: "Brief, Phases and Plan"
location: "L81"
tags:
  - graphify/concept
  - graphify/EXTRACTED
  - community/Brief_Phases_and_Plan
---

# Q1: CAD application

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[docsPROJECT_BRIEF|docs/PROJECT_BRIEF.md]]
> PHASE 4 - the CAD/CAM product (built last. Plan only until I approve docs/PRODUCT_ROADMAP.md, updated after Phase 3)
> Q1  CAD application: sketcher, feature tree, parametric editing, assemblies.
> Q2  CAM application: setups and work coordinate systems, stock, tool library, operations (roughing, finishing, 3+2, continuous 5-axis), simulation view, machine models and machine/fixture collision.
> Q3  Output: post-processors and G-code for our own controllers (first test target: Mazak ISO on a VARIAXIS 630-5X with an M640M), simulating the emitted G-code.
> Q4  Drawings and import: 2D drawing generation (views, sections, dimensions) and DWG/DXF/PDF import.
> Q5  CMM: inspection planning, probe paths, deviation reports.
> Phase 4 items are not started earlier. The earlier phases only have to keep them possible through the interfaces in sections 2 and 3.

Open in VS Code: [docs/PROJECT_BRIEF.md:81](vscode://file/C:/Users/3agamawy/fieldgeom/docs/PROJECT_BRIEF.md:81)
<!-- context:end -->

## Connections
- [[A design made in Q1 cannot be exported as STEP]] - `references` [EXTRACTED]
- [[C2 no STEP export in the product; a design leaves only as a mesh, a drawing or a toolpath]] - `references` [INFERRED]
- [[Farjana, Han 2018 Persistent Identification of Topological Entities in CAD (not retrieved)]] - `conceptually_related_to` [EXTRACTED]
- [[Local edits of imported geometry are not available]] - `references` [EXTRACTED]
- [[Phase 4 the CADCAM product, built last]] - `references` [EXTRACTED]
- [[Q1.1 Feature tree]] - `references` [EXTRACTED]
- [[Q1.2 Sketcher (needs a 2D constraint solver, the largest new component in Q1)]] - `references` [EXTRACTED]
- [[Q1.3 Features extrude, revolve, hole, pattern, shell, blends]] - `references` [EXTRACTED]
- [[Q1.4 Assemblies parts placed by transforms, then by mates]] - `references` [EXTRACTED]
- [[Q1.5 Imported parts as a base feature]] - `references` [EXTRACTED]

#graphify/concept #graphify/EXTRACTED #community/Brief_Phases_and_Plan
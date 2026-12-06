---
source_file: "docs/PROJECT_BRIEF.md"
type: "concept"
community: "Assembly Representation Mapping"
location: "L85"
tags:
  - graphify/concept
  - graphify/EXTRACTED
  - community/Assembly_Representation_Mapping
---

# Q5: CMM inspection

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

Open in VS Code: [docs/PROJECT_BRIEF.md:85](vscode://file/C:/Users/3agamawy/fieldgeom/docs/PROJECT_BRIEF.md:85)
<!-- context:end -->

## Connections
- [[A defect traces straight to the design face, its STEP entity and instance, with its own error bound]] - `conceptually_related_to` [INFERRED]
- [[Inspection (CMM) probe contact is a sphere cast followed by the certified distance at the contact]] - `references` [INFERRED]
- [[Liu et al. 2020 Optimal Path Planning for Automated Dimensional Inspection]] - `conceptually_related_to` [EXTRACTED]
- [[Phase 4 the CADCAM product, built last]] - `references` [EXTRACTED]
- [[Q5.1 Inspection plan]] - `references` [EXTRACTED]
- [[Q5.2 Probe paths]] - `references` [EXTRACTED]
- [[Q5.3 Deviation reports]] - `references` [EXTRACTED]
- [[Q5.4 Output for measuring machines]] - `references` [EXTRACTED]
- [[Queries (section 10) closest point, ray and sphere cast, slice, deviation, clearance, engagement, mass properties]] - `references` [EXTRACTED]

#graphify/concept #graphify/EXTRACTED #community/Assembly_Representation_Mapping
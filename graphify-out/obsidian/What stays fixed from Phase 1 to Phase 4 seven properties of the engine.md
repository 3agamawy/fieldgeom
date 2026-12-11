---
source_file: "docs/PRODUCT_ROADMAP.md"
type: "concept"
community: "Community 3"
location: "L10"
tags:
  - graphify/concept
  - graphify/EXTRACTED
  - community/Community_3
---

# What stays fixed from Phase 1 to Phase 4: seven properties of the engine

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[docsPRODUCT_ROADMAP|docs/PRODUCT_ROADMAP.md]] › Product roadmap (Phase 4)
> **2026-12-10.** This page breaks down Phase 4 only. The whole plan, every phase and step in one
> sequence, is in [[ROADMAP|ROADMAP.md]]. On that day you added 22 steps to it, #1 to #22. Two of
> them stand in Phase 4 and are in section 2 below: #21 (derivatives by parameter, and boundary
> integrals) and #22 (meshes with a certified tolerance, and selective STEP export). A step of
> Phase 1.5 meets this page as well: #9 (scan read-outs by status, and coverage per face) prepares
> Q5.3. Step #22 went against one line of section 2 below and against brief section 6. You confirmed
> it the same day (`docs/DECISIONS.md`, U39), and both are changed.

Open in VS Code: [docs/PRODUCT_ROADMAP.md:10](vscode://file/C:/Users/3agamawy/fieldgeom/docs/PRODUCT_ROADMAP.md:10)
<!-- context:end -->

## Connections
- [[Edits are commands on the field graph (undo, redo, history)]] - `references` [EXTRACTED]
- [[Every result carries an error bound]] - `references` [EXTRACTED]
- [[Importers and exporters are plugins behind interfaces]] - `references` [EXTRACTED]
- [[Long-running work runs as cancellable jobs with progress]] - `references` [EXTRACTED]
- [[Persistent identity (patch_id) each surface patch maps back to its face and assembly instance]] - `references` [EXTRACTED]
- [[S5 one facade fgapi with three faces (C++, Python, HTTP service); clients contain no geometry code]] - `references` [INFERRED]
- [[The field graph is the design model parametric, editable, serializable, diffable]] - `references` [EXTRACTED]
- [[docsPRODUCT_ROADMAP]] - `references` [EXTRACTED]

#graphify/concept #graphify/EXTRACTED #community/Community_3
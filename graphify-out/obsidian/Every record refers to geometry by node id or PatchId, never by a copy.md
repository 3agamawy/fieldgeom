---
source_file: "docs/PRODUCT_ROADMAP.md"
type: "rationale"
community: "Product Readiness and Identity"
location: "L147"
tags:
  - graphify/rationale
  - graphify/EXTRACTED
  - community/Product_Readiness_and_Identity
---

# Every record refers to geometry by node id or PatchId, never by a copy

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

**Why:** That lets a toolpath, a dimension or an inspection item say that its input changed after an edit

> [!quote] [[docsPRODUCT_ROADMAP|docs/PRODUCT_ROADMAP.md]] › Product roadmap (Phase 4) › 4. Data-model sketches for the later records
> Every record refers to geometry by node id or `PatchId`, never by a copy of the geometry. That is
> what lets a toolpath, a dimension or an inspection item say "my input changed" after an edit.

Open in VS Code: [docs/PRODUCT_ROADMAP.md:147](vscode://file/C:/Users/3agamawy/fieldgeom/docs/PRODUCT_ROADMAP.md:147)
<!-- context:end -->

## Connections
- [[Data-model sketches of later records Selection, Sketch, Feature, Stock, Setup, Tool, Operation, Toolpath, Post, Machine, Drawing, InspectionPlan]] - `references` [EXTRACTED]
- [[Persistent identity (patch_id) each surface patch maps back to its face and assembly instance]] - `references` [EXTRACTED]

#graphify/rationale #graphify/EXTRACTED #community/Product_Readiness_and_Identity
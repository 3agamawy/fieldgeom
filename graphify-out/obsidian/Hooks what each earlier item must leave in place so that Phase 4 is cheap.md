---
source_file: "docs/PRODUCT_ROADMAP.md"
type: "rationale"
community: "Community 168"
location: "L93"
tags:
  - graphify/rationale
  - graphify/EXTRACTED
  - community/Community_168
---

# Hooks: what each earlier item must leave in place so that Phase 4 is cheap

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

**Why:** Each hook is cheap when its item is built and expensive to add afterwards

> [!quote] [[docsPRODUCT_ROADMAP|docs/PRODUCT_ROADMAP.md]] › Product roadmap (Phase 4) › 2. Proposed breakdown of Phase 4 › Order
> Q2 and Q3 rest on Phase 2 and on M4 to M6. Q1 rests on M7. Q4 rests on M5 and M7. Q5 rests on
> queries that exist from Phase 1 on. The brief's numbering is one possible order. A machining-first
> order (Q2, Q3, Q5, then Q1, Q4) would reach "G-code for our own controllers" sooner. #21 goes with
> Q5 and Q2, and #22 with Q1 and Q4. This is yours to choose when this page is updated after
> Phase 3.
>

Open in VS Code: [docs/PRODUCT_ROADMAP.md:113](vscode://file/C:/Users/3agamawy/fieldgeom/docs/PRODUCT_ROADMAP.md:113)
<!-- context:end -->

## Connections
- [[Hook C1 and C2 a sweep is a leaf with the move index as its instance; cells record the first move that cut them]] - `references` [EXTRACTED]
- [[Hook C3 the toolpath format keeps arcs and the tool axis; stock is a field node; a setup has a frame]] - `references` [EXTRACTED]
- [[Hook C4 a strategy is a function registered by name that returns a toolpath]] - `references` [EXTRACTED]
- [[Hook M4 motion is expressed as tool poses over time, independent of any machine]] - `references` [EXTRACTED]
- [[Hook M5 curves traced on fields are a reusable result type with identity]] - `references` [EXTRACTED]
- [[Hook M6 accessibility is a query with a bound, not a voxel map]] - `references` [EXTRACTED]
- [[Hook M7 feature history as a view, sketch profiles, blends, mass properties, meshing, names for split faces]] - `references` [EXTRACTED]
- [[Hook P1 and P2 engine facade, job context and command log exist from the first import; the project file has a schema version]] - `references` [EXTRACTED]
- [[Hook P1 the importer returns diagnostics, census, units, the assembly tree and the source entity of every face]] - `references` [EXTRACTED]
- [[Hook P2 every result carries a PatchId; a face table with a geometric signature; a canonical text form of the graph]] - `references` [EXTRACTED]
- [[Hook P2 selections are stored as lists of PatchId, not as screen state]] - `references` [EXTRACTED]
- [[Hook P3 nothing above the backend interface knows the GPU technology; cache builds are cancellable jobs]] - `references` [EXTRACTED]
- [[Hook P4 a versioned service protocol; picking returns PatchId and ElementRef; the UI keeps no model state]] - `references` [EXTRACTED]
- [[Hook P5 B-spline faces become evaluated faces]] - `references` [EXTRACTED]
- [[Hook P6 the census of real files and the data to match faces between two exports]] - `references` [EXTRACTED]
- [[docsPRODUCT_ROADMAP]] - `references` [EXTRACTED]

#graphify/rationale #graphify/EXTRACTED #community/Community_168
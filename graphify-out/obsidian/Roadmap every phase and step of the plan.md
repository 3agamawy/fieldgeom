---
source_file: "docs/ROADMAP.md"
type: "document"
community: "Community 292"
location: "L1"
tags:
  - graphify/document
  - graphify/EXTRACTED
  - community/Community_292
---

# Roadmap: every phase and step of the plan

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[ROADMAP|docs/ROADMAP.md]]
> **Roadmap: every phase and step of the plan**
>
> **Status on 2026-12-10.** Phase 1 is built up to P6. Next come the open points of P6, then steps #1
> to #7 with the first part of #20, then the owner's review of Phase 1 (Gate 1). Nothing of Phases 1.5 to 4 is started.
>
> This page is the one plan of the project, in the order it is built. It holds two kinds of steps,
> and they are steps of the same plan:
>
> - the steps of the [[docsPROJECT_BRIEF|brief]], section 5: P0 to P6 (Phase 1), C1 to C4 (Phase 2), M4
>   to M7 (Phase 3), Q1 to Q5 (Phase 4), and the gates;
> - the 22 steps that the owner added on 2026-12-10, numbered #1 to #22 as the owner gave them
>   ([[docsDECISIONS|DECISIONS.md]], U34 and U38). Each stands in the phase it belongs to. Phase 1.5
>   came with them.
>
> Everything the plan held before 2026-12-10 still holds, done or not yet done. The additions take
> nothing away. Where they go beyond the brief is listed
> at the end.
>
> For every step: its pass marks are explained and confirmed with the owner before it starts, and it
> ends with a report of what was measured.
>
> **Sign convention: NEGATIVE inside (union = min). Units: millimetres.**
>
> Two labels are used on this page and in the [[README|README]]. They are never mixed:
>
> - **Implemented & Measured**: built, with a test or a benchmark that was run. Each figure names its
>   report.
> - **Planned / Roadmap (Modelled, not yet measured)**: not built. A figure under this label is
>   arithmetic or an estimate, and says which.
>
> Related pages: [[docsTASKS|TASKS.md]] (the same steps as a checklist, with the status day by day),
> [[docsCOST_PLAN|COST_PLAN.md]] (the build order of Phase 1), [[docsPRODUCT_ROADMAP|PRODUCT_ROADMAP.md]]
> (the breakdown of Phase 4 and what the earlier phases must leave in place),
> [[REFERENCES_1|REFERENCES.md]] (the prior art each step draws on), and [[docsDECISIONS|DECISIONS.md]]
> (why things are built as they are, and X1 to X8: approaches that are ruled out, so that later work
> does not bring them back).
>
> **All steps in order**
>
> "Built today" is short for **Implemented & Measured**. The figures are under each step.
>
> | Step | What it delivers | Status |
> |---|---|---|
> | **Phase 1** | **STEP in, distance-field engine, see it** | **in progress** |
> | P0 | Repository, build, test runner, benchmark harness | done |
> | P1 | STEP reader, with a first view | done, 2026-12-03 |
> | Gate S1 | The owner checks the views and the sample files | passed, 2026-12-05 |
> | P2 | B-rep to field: the float64 reference, with slices | done, 2026-12-05 and 2026-12-06 |
> | View | The view, finished | done, 2026-12-06 |
> | P3 | GPU evaluation: the speed check, then the engine on the GPU | done, 2026-12-07 and 2026-12-08 |
> | P5 | Freeform faces, on the processor and on the GPU | done, 2026-12-08 and 2026-12-09 |
> | P4 | The web viewer | built, marks measured on 2026-12-10. The owner's own check is to come |
> | P6 | Hardening on real files | run on 2026-12-09 and 2026-12-10. Two of seven items are open |
> | #1 | Face ID and tool-role provenance record | planned, next. Built today: `PatchId` (node, face, instance) on every answer |
> | #2 | Local-frame float32 precision guard | planned. Built today: bricks in the frame of their own cell, with an error bound per cell |
> | #3 | Directed rounding behind a trait, and Linux CI | planned. Built today: outward rounding by `nextafter` on the processor |
> | #4 | Seam-free canonical primitives | planned. Built today: fingerprints that ignore seams, position and orientation |
> | #5 | `.shape.json` frozen as a wire format | planned. Built today: the shape file, version 1, deterministic |
> | #20, first part | Shapes written in Python, saved as `.shape.json` | planned. Built today: Python loads parts and runs simulations |
> | #6 | Field certification apart from process data and motion | planned. Built today: the layering of the modules, checked in the build |
>
> *… 761 more lines in the source.*

Open in VS Code: [docs/ROADMAP.md:1](vscode://file/C:/Users/3agamawy/fieldgeom/docs/ROADMAP.md:1)
<!-- context:end -->

## Connections
- [[All steps in order]] - `contains` [EXTRACTED]
- [[Phase 1.5 live surface without a mesh, inspection and DFM]] - `contains` [EXTRACTED]
- [[Phase 1 STEP in, distance-field engine, see it]] - `contains` [EXTRACTED]
- [[Phase 2 cuts, and CAM for the shop floor]] - `contains` [EXTRACTED]
- [[Phase 3 deeper engine]] - `contains` [EXTRACTED]
- [[Phase 4 the CADCAM product, built last]] - `contains` [EXTRACTED]
- [[ROADMAP]] - `contains` [EXTRACTED]
- [[What is ruled out]] - `contains` [EXTRACTED]
- [[Where the added steps go beyond the brief]] - `contains` [EXTRACTED]

#graphify/document #graphify/EXTRACTED #community/Community_292
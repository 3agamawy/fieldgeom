---
source_file: "docs/COST_PLAN.md"
type: "concept"
community: "Geometry Reader"
location: "L60"
tags:
  - graphify/concept
  - graphify/EXTRACTED
  - community/Geometry_Reader
---

# GATE S1 (hard): step 2 starts only when the user explicitly says so

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

**Why:** The user checks the views and samples/step before more is spent

> [!quote] [[docsCOST_PLAN|docs/COST_PLAN.md]] › Cost plan › New order
> **Kept cheap to check independently later:** step 1 adds the model's bounding box (per solid and in
> total, in mm) to `fg inspect --json`. Step 2 adds `fg probe --points <file> --json`, which takes a
> list of points and writes the results in a fixed machine-readable form, besides the one-point form.
> An independent check against Open CASCADE (OCCT), used only in tests and never in the product, was
> discussed on 2026-12-03 and deferred. Estimate if added: $90-155, mostly in step 2. It would change
> the brief's rule against OpenCascade, so it needs the user's yes. Raise it again at GATE S1.

Open in VS Code: [docs/COST_PLAN.md:60](vscode://file/C:/Users/3agamawy/fieldgeom/docs/COST_PLAN.md:60)

Groups it belongs to:

- The cost plan's four steps and the hard gate between the first two: with [[Step 1 finish P1, with the edge view (fg inspect and fg view)]], [[Step 2 P2 slimmed, with slices (fg probe)]], [[Step 3 finish the view]], [[Step 4 GPU speed check at equal error bound]]
<!-- context:end -->

## Connections
- [[A3 should B-spline edge curves be handled before P5 Recommendation yes]] - `references` [EXTRACTED]
- [[A5 an independent check against Open CASCADE, in tests only Recommendation yes]] - `references` [EXTRACTED]
- [[An independent check against Open CASCADE in tests only discussed and deferred]] - `references` [EXTRACTED]
- [[Current state step 1 is done, stopped at GATE S1]] - `references` [EXTRACTED]
- [[GATE 1 stop after P6 for the review of Phase 1]] - `conceptually_related_to` [INFERRED]
- [[Step 1 finish P1, with the edge view (fg inspect and fg view)]] - `references` [EXTRACTED]
- [[Step 2 started on 2026-12-05 (GATE S1 open) parts 2a, 2b, 2c, then 2d B-spline edge curves behind its own gate]] - `references` [EXTRACTED]
- [[Step 2 P2 slimmed, with slices (fg probe)]] - `references` [EXTRACTED]
- [[Waiting on the user GATE S1, A3, A5, real files, CAD systems, CUDA, Node.js]] - `references` [EXTRACTED]
- [[docsCOST_PLAN]] - `references` [EXTRACTED]

#graphify/concept #graphify/EXTRACTED #community/Geometry_Reader
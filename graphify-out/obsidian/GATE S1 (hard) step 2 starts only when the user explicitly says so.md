---
source_file: "docs/COST_PLAN.md"
type: "concept"
community: "Open Questions and Later Items"
location: "L60"
tags:
  - graphify/concept
  - graphify/EXTRACTED
  - community/Open_Questions_and_Later_Items
---

# GATE S1 (hard): step 2 starts only when the user explicitly says so

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

**Why:** The user checks the views and samples/step before more is spent

> [!quote] [[docsCOST_PLAN|docs/COST_PLAN.md]] › Cost plan
> **GATE S1: hard stop after step 1**
>
> After step 1, stop and wait for the user. Do not start step 2 in any form: no spec changes, tests,
> code or prototypes for it. Step 2 starts only when the user, having checked, says explicitly to
> start step 2. A general "continue", or a reply about something else, does not open the gate. The
> rule in `PROJECT_BRIEF.md` section 9 that P1 to P6 run without waiting does not apply here.
>
> Besides the usual stop report, the gate report lists:
> 1. Every file in `samples/step/` and every public sample, with the path of its view and whether it
>    loaded, partly loaded (and what was left out), holds no solid, or failed.
> 2. How to open the views. Claude can open them in the browser pane when asked.
>
> What the user checks:
> - In each view: is the shape right, is the size right in mm, are the assembly parts in the right
>   places, are faces missing or extra?
> - In `samples/step/`: are the right files there, and did each one load? The folder was empty on
>   2026-12-03, so until the user adds files only the public samples can be checked.
>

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
- [[Step 2 P2 slimmed, with slices (fg probe)]] - `references` [EXTRACTED]
- [[Waiting on the user GATE S1, A3, A5, real files, CAD systems, CUDA, Node.js]] - `references` [EXTRACTED]
- [[docsCOST_PLAN]] - `references` [EXTRACTED]

#graphify/concept #graphify/EXTRACTED #community/Open_Questions_and_Later_Items
---
source_file: "docs/COST_PLAN.md"
type: "concept"
community: "Step 1 Commands and Report"
location: "L19"
tags:
  - graphify/concept
  - graphify/EXTRACTED
  - community/Step_1_Commands_and_Report
---

# Step 1: finish P1, with the edge view (fg inspect and fg view)

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[docsCOST_PLAN|docs/COST_PLAN.md]] › Cost plan › New order
> | Step | Deliverable | Est. hours | Est. cost |
> |---|---|---|---|
> | 1. Finish P1, with the edge view | `fg inspect` on the public NIST and STEPcode samples and on any file in `samples/step/`: entities, units, topology, tolerance, unsupported list. `fg view model.step` writes the first version of the view: a 3D edge outline beside the inspect report (see "The view") | 2-4 | $52-104 |

Open in VS Code: [docs/COST_PLAN.md:19](vscode://file/C:/Users/3agamawy/fieldgeom/docs/COST_PLAN.md:19)

Groups it belongs to:

- The cost plan's four steps and the hard gate between the first two: with [[GATE S1 (hard) step 2 starts only when the user explicitly says so]], [[Step 2 P2 slimmed, with slices (fg probe)]], [[Step 3 finish the view]], [[Step 4 GPU speed check at equal error bound]]
<!-- context:end -->

## Connections
- [[Current state step 1 is done, stopped at GATE S1]] - `references` [EXTRACTED]
- [[GATE S1 (hard) step 2 starts only when the user explicitly says so]] - `references` [EXTRACTED]
- [[P1 STEP reader (own, read-only)]] - `references` [EXTRACTED]
- [[Phase 1 build plan in the current order (steps 1 to 4, Gate S1)]] - `semantically_similar_to` [INFERRED]
- [[The view (fg view) one self-contained offline HTML page per model under outview]] - `references` [EXTRACTED]
- [[docsCOST_PLAN]] - `references` [EXTRACTED]
- [[inspect()]] - `implements` [INFERRED]

#graphify/concept #graphify/EXTRACTED #community/Step_1_Commands_and_Report
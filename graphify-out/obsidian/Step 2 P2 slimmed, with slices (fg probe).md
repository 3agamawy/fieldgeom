---
source_file: "docs/COST_PLAN.md"
type: "concept"
community: "Expected Geometry Checks"
location: "L21"
tags:
  - graphify/concept
  - graphify/EXTRACTED
  - community/Expected_Geometry_Checks
---

# Step 2: P2 slimmed, with slices (fg probe)

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[docsCOST_PLAN|docs/COST_PLAN.md]] › Cost plan › New order
> | Step | Deliverable | Est. hours | Est. cost |
> |---|---|---|---|
> | 2. P2, slimmed, with slices | `fg probe`: distance, sign, face and instance id, error bound and status at any point. As each part lands, the view gains slices coloured by distance and by face id, then the error-bound heat map | 7-12 | $182-312 |

Open in VS Code: [docs/COST_PLAN.md:21](vscode://file/C:/Users/3agamawy/fieldgeom/docs/COST_PLAN.md:21)

Groups it belongs to:

- The cost plan's four steps and the hard gate between the first two: with [[Step 1 finish P1, with the edge view (fg inspect and fg view)]], [[GATE S1 (hard) step 2 starts only when the user explicitly says so]], [[Step 3 finish the view]], [[Step 4 GPU speed check at equal error bound]]
<!-- context:end -->

## Connections
- [[Changed on 2026-12-05 GATE S1 is open; step 2 is built in parts 2a, 2b and 2c with a cost line after each, and 2d (B-spline edge curves) follows behind its own gate]] - `references` [EXTRACTED]
- [[GATE S1 (hard) step 2 starts only when the user explicitly says so]] - `references` [EXTRACTED]
- [[P2 B-rep to field, CPU float64 reference]] - `references` [EXTRACTED]
- [[Slimmed P2 criteria 1 to 18 and 22, no Python bindings]] - `references` [EXTRACTED]
- [[docsCOST_PLAN]] - `references` [EXTRACTED]
- [[fg probe (planned) distance, sign, face and instance id, bound and status at a point]] - `references` [EXTRACTED]

#graphify/concept #graphify/EXTRACTED #community/Expected_Geometry_Checks
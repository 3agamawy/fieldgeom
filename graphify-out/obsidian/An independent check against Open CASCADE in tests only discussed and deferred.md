---
source_file: "docs/COST_PLAN.md"
type: "concept"
community: "Open Questions and Later Items"
location: "L44"
tags:
  - graphify/concept
  - graphify/EXTRACTED
  - community/Open_Questions_and_Later_Items
---

# An independent check against Open CASCADE in tests only: discussed and deferred

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[docsCOST_PLAN|docs/COST_PLAN.md]] › Cost plan › New order
> **Kept cheap to check independently later:** step 1 adds the model's bounding box (per solid and in
> total, in mm) to `fg inspect --json`. Step 2 adds `fg probe --points <file> --json`, which takes a
> list of points and writes the results in a fixed machine-readable form, besides the one-point form.
> An independent check against Open CASCADE (OCCT), used only in tests and never in the product, was
> discussed on 2026-12-03 and deferred. Estimate if added: $90-155, mostly in step 2. It would change
> the brief's rule against OpenCascade, so it needs the user's yes. Raise it again at GATE S1.

Open in VS Code: [docs/COST_PLAN.md:44](vscode://file/C:/Users/3agamawy/fieldgeom/docs/COST_PLAN.md:44)
<!-- context:end -->

## Connections
- [[A5 an independent check against Open CASCADE, in tests only Recommendation yes]] - `references` [EXTRACTED]
- [[GATE S1 (hard) step 2 starts only when the user explicitly says so]] - `references` [EXTRACTED]
- [[No B-rep modeling kernel and no OpenCascade; ask before using any external reader]] - `conceptually_related_to` [EXTRACTED]

#graphify/concept #graphify/EXTRACTED #community/Open_Questions_and_Later_Items
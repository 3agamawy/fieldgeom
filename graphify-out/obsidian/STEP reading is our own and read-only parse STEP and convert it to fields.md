---
source_file: "docs/PROJECT_BRIEF.md"
type: "rationale"
community: "Product Readiness and Identity"
location: "L19"
tags:
  - graphify/rationale
  - graphify/INFERRED
  - community/Product_Readiness_and_Identity
---

# STEP reading is our own and read-only: parse STEP and convert it to fields

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[docsPROJECT_BRIEF|docs/PROJECT_BRIEF.md]]
> - STEP reading is our own and read-only: we parse STEP and convert it to fields. We do not build a B-rep modeling kernel (no B-rep Booleans, fillets or healing). Do not use OpenCascade or another B-rep kernel. If you conclude our own reader cannot reach the goal, stop and ask me before using any external reader.

Open in VS Code: [docs/PROJECT_BRIEF.md:19](vscode://file/C:/Users/3agamawy/fieldgeom/docs/PROJECT_BRIEF.md:19)
<!-- context:end -->

## Connections
- [[Decisions already made (brief section 2)]] - `references` [EXTRACTED]
- [[Design principles]] - `references` [INFERRED]
- [[No B-rep modeling kernel and no OpenCascade; ask before using any external reader]] - `references` [EXTRACTED]
- [[P1 STEP reader (own, read-only)]] - `rationale_for` [INFERRED]
- [[STEP, DWG, PDF and STL import were out of scope]] - `conceptually_related_to` [INFERRED]
- [[fieldgeom column STEP read-only and STL, faces become field leaves, an analytic field graph, batch f(p) with distance, face id and bound, Booleans are min and max, a GPU brick cache with a ce_f3cefd06]] - `references` [INFERRED]

#graphify/rationale #graphify/INFERRED #community/Product_Readiness_and_Identity
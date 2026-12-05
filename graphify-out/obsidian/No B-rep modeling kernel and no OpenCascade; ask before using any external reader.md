---
source_file: "docs/PROJECT_BRIEF.md"
type: "rationale"
community: "Brief, Phases and Plan"
location: "L19"
tags:
  - graphify/rationale
  - graphify/EXTRACTED
  - community/Brief_Phases_and_Plan
---

# No B-rep modeling kernel and no OpenCascade; ask before using any external reader

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[docsPROJECT_BRIEF|docs/PROJECT_BRIEF.md]]
> - STEP reading is our own and read-only: we parse STEP and convert it to fields. We do not build a B-rep modeling kernel (no B-rep Booleans, fillets or healing). Do not use OpenCascade or another B-rep kernel. If you conclude our own reader cannot reach the goal, stop and ask me before using any external reader.

Open in VS Code: [docs/PROJECT_BRIEF.md:19](vscode://file/C:/Users/3agamawy/fieldgeom/docs/PROJECT_BRIEF.md:19)
<!-- context:end -->

## Connections
- [[A5 an independent check against Open CASCADE, in tests only Recommendation yes]] - `conceptually_related_to` [EXTRACTED]
- [[An independent check against Open CASCADE in tests only discussed and deferred]] - `conceptually_related_to` [EXTRACTED]
- [[B-rep kernel column (Open CASCADE, Parasolid) editable B-rep, topology and NURBS, case-by-case surface intersection, Booleans rebuild topology, mostly serial CPU with healing, tessellate then render]] - `conceptually_related_to` [INFERRED]
- [[CLAUDE]] - `references` [EXTRACTED]
- [[Local edits of imported geometry are not available]] - `conceptually_related_to` [EXTRACTED]
- [[Not planned at all STEP export, B-rep operations, a B-rep kernel, force and wear physics, compensation, firmware]] - `conceptually_related_to` [EXTRACTED]
- [[STEP reading is our own and read-only parse STEP and convert it to fields]] - `references` [EXTRACTED]
- [[The face-set leaf (section 4) an imported solid is one leaf with the exact distance to its trimmed faces]] - `references` [EXTRACTED]

#graphify/rationale #graphify/EXTRACTED #community/Brief_Phases_and_Plan
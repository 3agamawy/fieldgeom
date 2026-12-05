---
source_file: "docs/ARCHITECTURE.md"
type: "concept"
community: "Face-Set Leaf and Numerics"
location: "L589"
tags:
  - graphify/concept
  - graphify/EXTRACTED
  - community/Face-Set_Leaf_and_Numerics
---

# MinRange and MaxRange take a contiguous run of leaves (assembly occurrences, stock moves)

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[docsARCHITECTURE|docs/ARCHITECTURE.md]] › Architecture › 5. From graph to program
> - **`MinRange` / `MaxRange`** take a contiguous run of leaves. An assembly is one `MinRange` over
>   its occurrences. A stock with 500,000 moves (Phase 2) is one `MinRange` over 500,000 sweep
>   leaves, and the cache stores, per region, the short list of indices that matter there. This is
>   Sullivan's per-cell reference list.

Open in VS Code: [docs/ARCHITECTURE.md:589](vscode://file/C:/Users/3agamawy/fieldgeom/docs/ARCHITECTURE.md:589)
<!-- context:end -->

## Connections
- [[Assemblies a union of Transform nodes over shared FaceSet nodes; touching parts report bound-only]] - `references` [EXTRACTED]
- [[From graph to program (section 5) compile gives an immutable program of leaves and a tape]] - `references` [EXTRACTED]
- [[Sullivan et al. 2012 High Accuracy NC Milling Simulation Using Composite ADFs]] - `cites` [EXTRACTED]

#graphify/concept #graphify/EXTRACTED #community/Face-Set_Leaf_and_Numerics
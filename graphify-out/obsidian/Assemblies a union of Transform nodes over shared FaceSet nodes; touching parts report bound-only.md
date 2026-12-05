---
source_file: "docs/ARCHITECTURE.md"
type: "concept"
community: "Face-Set Leaf and Numerics"
location: "L497"
tags:
  - graphify/concept
  - graphify/EXTRACTED
  - community/Face-Set_Leaf_and_Numerics
---

# Assemblies: a union of Transform nodes over shared FaceSet nodes; touching parts report bound-only

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[docsARCHITECTURE|docs/ARCHITECTURE.md]] › Architecture › 4. Imported B-rep: the face-set leaf
> **4.9 Assemblies**
>
> A STEP assembly is a tree of occurrences, each placing a part or a sub-assembly with a rigid
> transform. It becomes a union of `Transform` nodes over shared `FaceSet` nodes, and each occurrence
> gets an entry in the instance table (section 9).
>
> - Outside all parts, the union's value is the smallest part distance, which is the true distance
>   to the assembly. It is certified wherever the witness check passes.
> - Where two parts touch face to face, which is normal in an assembly, the closest point of one part
>   lies on the other. The witness check fails there by design and the result is bound-only. These
>   places are listed in the P6 report, as the brief decides.
> - Every occurrence is also a node of its own, so the viewer can evaluate, mesh and show one part
>   without its neighbours.
>

Open in VS Code: [docs/ARCHITECTURE.md:497](vscode://file/C:/Users/3agamawy/fieldgeom/docs/ARCHITECTURE.md:497)
<!-- context:end -->

## Connections
- [[Assembly]] - `conceptually_related_to` [INFERRED]
- [[MinRange and MaxRange take a contiguous run of leaves (assembly occurrences, stock moves)]] - `references` [EXTRACTED]
- [[P2 criterion 18 assemblies, with contacts reported as bound-only]] - `references` [INFERRED]
- [[P6 hardening on real files]] - `references` [EXTRACTED]
- [[The face-set leaf (section 4) an imported solid is one leaf with the exact distance to its trimmed faces]] - `references` [EXTRACTED]
- [[The face-set leaf is built in ten steps, each with its tests first]] - `references` [INFERRED]
- [[The witness check a bound becomes a certified distance when the siblings are tested at the closest point]] - `references` [EXTRACTED]
- [[U6 ties on coincident and tangent surfaces are broken by index and reported as bound-only]] - `semantically_similar_to` [INFERRED]

#graphify/concept #graphify/EXTRACTED #community/Face-Set_Leaf_and_Numerics
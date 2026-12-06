---
source_file: "docs/ARCHITECTURE.md"
type: "concept"
community: "Assembly Representation Mapping"
location: "L498"
tags:
  - graphify/concept
  - graphify/EXTRACTED
  - community/Assembly_Representation_Mapping
---

# Assemblies: a union of Transform nodes over shared FaceSet nodes; touching parts report bound-only

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[docsARCHITECTURE|docs/ARCHITECTURE.md]] › Architecture › 3. Field graph › 3.1 Nodes, parameters and ids
> The graph is a directed acyclic graph, so a sub-shape can be used more than once. An assembly is a
> union of `Transform` nodes over shared `FaceSet` nodes. All state is in the `Graph` value. There is
> no global registry.

Open in VS Code: [docs/ARCHITECTURE.md:167](vscode://file/C:/Users/3agamawy/fieldgeom/docs/ARCHITECTURE.md:167)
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

#graphify/concept #graphify/EXTRACTED #community/Assembly_Representation_Mapping
---
source_file: "docs/ARCHITECTURE.md"
type: "concept"
community: "Community 290"
location: "L568"
tags:
  - graphify/concept
  - graphify/INFERRED
  - community/Community_290
---

# As built in step 2: an import becomes one field, api::Scene

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[docsARCHITECTURE|docs/ARCHITECTURE.md]] › Architecture › 4. Imported B-rep: the face-set leaf › 4.9 Assemblies
> - Outside all parts, the union's value is the smallest part distance, which is the true distance
>   to the assembly. It is certified wherever the witness check passes.
> - Where two parts touch face to face, which is normal in an assembly, the closest point of one part
>   lies on the other. The witness check fails there by design and the result is bound-only. These
>   places are listed in the P6 report, as the brief decides.
> - Every occurrence is also a node of its own, so the viewer can evaluate, mesh and show one part
>   without its neighbours.
>
> As built in step 2 (`api::Scene`, `include/fieldgeom/api/scene.h`): an import becomes one field.
> Each solid is one `FaceSet` node, stored once. A part is the union of its solids, a component is
> the union of its part and one `Transform` node per child occurrence over the child's shared
> node, and the root is the union of the root components. `describe(scene, patch)` turns a `PatchId`
> back into part, solid, face and the path of occurrences. Nothing is dropped in silence:

Open in VS Code: [docs/ARCHITECTURE.md:574](vscode://file/C:/Users/3agamawy/fieldgeom/docs/ARCHITECTURE.md:574)
<!-- context:end -->

## Connections
- [[F7 an import becomes one field (apiScene) a FaceSet node per solid, unions for parts and components, a Transform per use]] - `references` [INFERRED]
- [[Scene]] - `implements` [INFERRED]

#graphify/concept #graphify/INFERRED #community/Community_290
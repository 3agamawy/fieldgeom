---
source_file: "docs/ARCHITECTURE.md"
type: "concept"
community: "Community 132"
location: "L539"
tags:
  - graphify/concept
  - graphify/INFERRED
  - community/Community_132
---

# As built in step 2: an import becomes one field, api::Scene

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[docsARCHITECTURE|docs/ARCHITECTURE.md]] › Architecture › 4. Imported B-rep: the face-set leaf › 4.9 Assemblies
> As built in step 2 (`api::Scene`, `include/fieldgeom/api/scene.h`): an import becomes one field.
> Each solid is one `FaceSet` node, stored once. A part is the union of its solids, a component is
> the union of its part and one `Transform` node per child occurrence over the child's shared
> node, and the root is the union of the root components. `describe(scene, patch)` turns a `PatchId`
> back into part, solid, face and the path of occurrences. Nothing is dropped in silence:

Open in VS Code: [docs/ARCHITECTURE.md:539](vscode://file/C:/Users/3agamawy/fieldgeom/docs/ARCHITECTURE.md:539)
<!-- context:end -->

## Connections
- [[F7 an import becomes one field (apiScene) a FaceSet node per solid, unions for parts and components, a Transform per use]] - `references` [INFERRED]
- [[Scene]] - `implements` [INFERRED]

#graphify/concept #graphify/INFERRED #community/Community_132
---
source_file: "docs/ARCHITECTURE.md"
type: "concept"
community: "Product Readiness and Identity"
location: "L524"
tags:
  - graphify/concept
  - graphify/EXTRACTED
  - community/Product_Readiness_and_Identity
---

# What the tests must show before the face set is relied on (section 4.11)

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
> As built in step 2 (`api::Scene`, `include/fieldgeom/api/scene.h`): an import becomes one field.
> Each solid is one `FaceSet` node, stored once. A part is the union of its solids, a component is
> the union of its part and one `Transform` node per child occurrence over the child's shared
> node, and the root is the union of the root components. `describe(scene, patch)` turns a `PatchId`
> back into part, solid, face and the path of occurrences. Nothing is dropped in silence:
>
> - a use that closes a cycle or names a missing component is left out and reported
>   (`scene.bad_occurrence`), and a part that no component uses is kept at the root
>   (`scene.part_not_placed`);
> - an assembly that expands to more than 200,000 placed solids is refused
>   (`scene.too_many_placements`), and an import without a solid has no field (`scene.empty`).
>

Open in VS Code: [docs/ARCHITECTURE.md:525](vscode://file/C:/Users/3agamawy/fieldgeom/docs/ARCHITECTURE.md:525)
<!-- context:end -->

## Connections
- [[P2 B-rep to field, CPU float64 reference]] - `references` [INFERRED]
- [[The face-set leaf (section 4) an imported solid is one leaf with the exact distance to its trimmed faces]] - `references` [EXTRACTED]
- [[specsP2]] - `references` [EXTRACTED]

#graphify/concept #graphify/EXTRACTED #community/Product_Readiness_and_Identity
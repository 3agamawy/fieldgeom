---
source_file: "docs/ARCHITECTURE.md"
type: "concept"
community: "Community 168"
location: "L527"
tags:
  - graphify/concept
  - graphify/EXTRACTED
  - community/Community_168
---

# Assemblies: a union of Transform nodes over shared FaceSet nodes; touching parts report bound-only

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[docsARCHITECTURE|docs/ARCHITECTURE.md]] › Architecture › 4. Imported B-rep: the face-set leaf › 4.6 Faces that cannot be evaluated exactly yet
> As built in step 2: the volume of a bound-only face is one box. For a B-spline surface it is the
> box of its control points, whose numbers are not validated before P5. A face on a surface of
> revolution or of linear extrusion gets no box yet. Such a face is counted as unbounded, the whole
> solid then has no answer anywhere (status `unknown`), and the diagnostic `face_set.unbounded` says
> so. The other diagnostics of this kind are `face_set.bound_only`, `face_set.open` (a shell that is
> not closed: never certified) and `face_set.inside_out`.

Open in VS Code: [docs/ARCHITECTURE.md:527](vscode://file/C:/Users/3agamawy/fieldgeom/docs/ARCHITECTURE.md:527)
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

#graphify/concept #graphify/EXTRACTED #community/Community_168
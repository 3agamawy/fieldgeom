---
source_file: "docs/ARCHITECTURE.md"
type: "concept"
community: "Community 168"
location: "L514"
tags:
  - graphify/concept
  - graphify/EXTRACTED
  - community/Community_168
---

# What a result from a face set promises: certified, with rounding, in-trim and tolerance terms

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[docsARCHITECTURE|docs/ARCHITECTURE.md]] › Architecture › 4. Imported B-rep: the face-set leaf › 4.6 Faces that cannot be evaluated exactly yet
> As built in step 2: the volume of a bound-only face is one box. For a B-spline surface it is the
> box of its control points, whose numbers are not validated before P5. A face on a surface of
> revolution or of linear extrusion gets no box yet. Such a face is counted as unbounded, the whole
> solid then has no answer anywhere (status `unknown`), and the diagnostic `face_set.unbounded` says
> so. The other diagnostics of this kind are `face_set.bound_only`, `face_set.open` (a shell that is
> not closed: never certified) and `face_set.inside_out`.

Open in VS Code: [docs/ARCHITECTURE.md:514](vscode://file/C:/Users/3agamawy/fieldgeom/docs/ARCHITECTURE.md:514)
<!-- context:end -->

## Connections
- [[Identity and provenance (section 9) PatchId is (node, face, instance), from ids that are never reused]] - `references` [EXTRACTED]
- [[The face-set leaf (section 4) an imported solid is one leaf with the exact distance to its trimmed faces]] - `references` [EXTRACTED]
- [[The witness check a bound becomes a certified distance when the siblings are tested at the closest point]] - `references` [EXTRACTED]

#graphify/concept #graphify/EXTRACTED #community/Community_168
---
source_file: "docs/ARCHITECTURE.md"
type: "concept"
community: "Community 204"
location: "L514"
tags:
  - graphify/concept
  - graphify/EXTRACTED
  - community/Community_204
---

# What a result from a face set promises: certified, with rounding, in-trim and tolerance terms

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[docsARCHITECTURE|docs/ARCHITECTURE.md]] › Architecture › 4. Imported B-rep: the face-set leaf › 4.6 Faces that cannot be evaluated exactly yet
> As built with the freeform faces (item 3, 2026-12-08): faces on B-spline surfaces and on surfaces of
> revolution and of linear extrusion are evaluated (section 4.10). What stays bound-only is a face
> whose surface is refused there, and a face whose loops do not close. Offset surfaces and the other
> kinds in `SurfaceKind::Unsupported` still have no box.

Open in VS Code: [docs/ARCHITECTURE.md:515](vscode://file/C:/Users/3agamawy/fieldgeom/docs/ARCHITECTURE.md:515)
<!-- context:end -->

## Connections
- [[Identity and provenance (section 9) PatchId is (node, face, instance), from ids that are never reused]] - `references` [EXTRACTED]
- [[The face-set leaf (section 4) an imported solid is one leaf with the exact distance to its trimmed faces]] - `references` [EXTRACTED]
- [[The witness check a bound becomes a certified distance when the siblings are tested at the closest point]] - `references` [EXTRACTED]

#graphify/concept #graphify/EXTRACTED #community/Community_204
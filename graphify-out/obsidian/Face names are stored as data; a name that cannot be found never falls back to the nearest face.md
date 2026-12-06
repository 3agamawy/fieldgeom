---
source_file: "docs/specs/P2.md"
type: "concept"
community: "Community 148"
location: "L199"
tags:
  - graphify/concept
  - graphify/EXTRACTED
  - community/Community_148
---

# Face names are stored as data; a name that cannot be found never falls back to the nearest face

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[specsP2|docs/specs/P2.md]] › P2 specification: B-rep to field, CPU float64 reference › 9. Added to step 2 on 2026-12-05 (`docs/DECISIONS.md`, U19)
> - **Face names** stored as data (feature, role such as "wall" or "floor", origin, number). A name
>   that cannot be found never falls back to the nearest face.

Open in VS Code: [docs/specs/P2.md:200](vscode://file/C:/Users/3agamawy/fieldgeom/docs/specs/P2.md:200)
<!-- context:end -->

## Connections
- [[L7 a face name is (feature, role, number) and holds where the face comes from now; a rebuild keeps the names and moves their origins]] - `references` [EXTRACTED]
- [[Part 2c, the feature layer records over the graph that say what a piece of geometry is; field-native, no B-rep]] - `references` [EXTRACTED]

#graphify/concept #graphify/EXTRACTED #community/Community_148
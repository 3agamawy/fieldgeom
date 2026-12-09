---
source_file: "docs/ARCHITECTURE.md"
type: "concept"
community: "Community 133"
location: "L910"
tags:
  - graphify/concept
  - graphify/EXTRACTED
  - community/Community_133
---

# Not given yet: a stable face name across re-imports, and names for the pieces of a split face

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[docsARCHITECTURE|docs/ARCHITECTURE.md]] › Architecture › 7. Spatial cache › 7.3 Subdivision
> A cell is split when its pruned program has more than a set number of leaves or faces and it is not
> at the maximum depth. Sullivan 2012 found 4 to work well for milling. The number is a tunable and
> the benchmarks will sweep it. The hierarchy is wide and shallow (several levels of 4 x 4 x 4 or
> 8 x 8 x 8) because that is what maps to a GPU (Keeter 2020, Barbier 2025). Cells that are certainly
> inside or certainly outside keep only their range.

Open in VS Code: [docs/ARCHITECTURE.md:910](vscode://file/C:/Users/3agamawy/fieldgeom/docs/ARCHITECTURE.md:910)
<!-- context:end -->

## Connections
- [[C5 matching faces between two exports of the same part]] - `conceptually_related_to` [INFERRED]
- [[Farjana, Han 2018 Persistent Identification of Topological Entities in CAD (not retrieved)]] - `cites` [EXTRACTED]
- [[Identity and provenance (section 9) PatchId is (node, face, instance), from ids that are never reused]] - `references` [EXTRACTED]
- [[M7 CAD modeling layer]] - `references` [EXTRACTED]
- [[P6 hardening on real files]] - `references` [EXTRACTED]
- [[U12 naming of faces that an edit splits or merges is done in M7]] - `semantically_similar_to` [INFERRED]

#graphify/concept #graphify/EXTRACTED #community/Community_133
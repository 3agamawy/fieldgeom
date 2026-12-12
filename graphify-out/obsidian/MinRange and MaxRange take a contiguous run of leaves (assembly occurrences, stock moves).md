---
source_file: "docs/ARCHITECTURE.md"
type: "concept"
community: "Community 168"
location: "L619"
tags:
  - graphify/concept
  - graphify/EXTRACTED
  - community/Community_168
---

# MinRange and MaxRange take a contiguous run of leaves (assembly occurrences, stock moves)

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[docsARCHITECTURE|docs/ARCHITECTURE.md]] › Architecture › 4. Imported B-rep: the face-set leaf › 4.9 Assemblies
> - an assembly that expands to more than 200,000 placed solids is refused
>   (`scene.too_many_placements`), and an import without a solid has no field (`scene.empty`).

Open in VS Code: [docs/ARCHITECTURE.md:619](vscode://file/C:/Users/3agamawy/fieldgeom/docs/ARCHITECTURE.md:619)
<!-- context:end -->

## Connections
- [[Assemblies a union of Transform nodes over shared FaceSet nodes; touching parts report bound-only]] - `references` [EXTRACTED]
- [[From graph to program (section 5) compile gives an immutable program of leaves and a tape]] - `references` [EXTRACTED]
- [[Sullivan et al. 2012 High Accuracy NC Milling Simulation Using Composite ADFs]] - `cites` [EXTRACTED]

#graphify/concept #graphify/EXTRACTED #community/Community_168
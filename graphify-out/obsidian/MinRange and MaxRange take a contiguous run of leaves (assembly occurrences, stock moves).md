---
source_file: "docs/ARCHITECTURE.md"
type: "concept"
community: "Community 16"
location: "L619"
tags:
  - graphify/concept
  - graphify/EXTRACTED
  - community/Community_16
---

# MinRange and MaxRange take a contiguous run of leaves (assembly occurrences, stock moves)

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[docsARCHITECTURE|docs/ARCHITECTURE.md]] › Architecture › 4. Imported B-rep: the face-set leaf › 4.10 Freeform faces (P5)
> **A surface that passes through itself** has no clear inside, and the rule of section 4.4 then calls
> wrong sides certain. Solids with freeform faces are therefore searched when they are prepared, from
> up to 144 places: a walk moves away from the surface without ever crossing it, so in a sound solid it
> stays on one side. When it meets both, the solid gets no side and the diagnostic
> `face_set.crossing`. Finding nothing proves nothing, and solids without freeform faces are not
> searched yet (`OPEN_QUESTIONS.md`, A7).

Open in VS Code: [docs/ARCHITECTURE.md:619](vscode://file/C:/Users/3agamawy/fieldgeom/docs/ARCHITECTURE.md:619)
<!-- context:end -->

## Connections
- [[Assemblies a union of Transform nodes over shared FaceSet nodes; touching parts report bound-only]] - `references` [EXTRACTED]
- [[From graph to program (section 5) compile gives an immutable program of leaves and a tape]] - `references` [EXTRACTED]
- [[Sullivan et al. 2012 High Accuracy NC Milling Simulation Using Composite ADFs]] - `cites` [EXTRACTED]

#graphify/concept #graphify/EXTRACTED #community/Community_16
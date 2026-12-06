---
source_file: "docs/specs/P1.md"
type: "concept"
community: "Assembly Representation Mapping"
location: "L8"
tags:
  - graphify/concept
  - graphify/EXTRACTED
  - community/Assembly_Representation_Mapping
---

# P1 goal: read a STEP file into neutral B-rep data, check it, and say exactly what is in it

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[specsP1|docs/specs/P1.md]] › P1 specification: STEP reader
> **1. Goal**
>
> Read a STEP file into neutral B-rep data, check it, and say exactly what is in it and what could
> not be used. Our own code, read-only. No distance is computed in P1. That is P2.
>
> What you can do when P1 is done: run `fg inspect part.step` on any STEP file and get a report of
> its units, its parts and assembly structure, every face and edge by kind, whether each solid is a
> valid closed shell, the tolerance the file really has, and a list of everything unsupported.
>

Open in VS Code: [docs/specs/P1.md:8](vscode://file/C:/Users/3agamawy/fieldgeom/docs/specs/P1.md:8)
<!-- context:end -->

## Connections
- [[Neutral, read-only B-rep data (fgbrep) Surface, Curve, Vertex, Edge, CoEdge, Loop, Face, Shell, Solid, Model]] - `references` [EXTRACTED]
- [[specsP1]] - `references` [EXTRACTED]

#graphify/concept #graphify/EXTRACTED #community/Assembly_Representation_Mapping
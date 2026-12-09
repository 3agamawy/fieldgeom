---
source_file: "docs/ARCHITECTURE.md"
type: "concept"
community: "Community 204"
location: "L569"
tags:
  - graphify/concept
  - graphify/EXTRACTED
  - community/Community_204
---

# From graph to program (section 5): compile gives an immutable program of leaves and a tape

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[docsARCHITECTURE|docs/ARCHITECTURE.md]] › Architecture › 4. Imported B-rep: the face-set leaf › 4.8 What a result from a face set promises
> - A face set names itself by a content id: the SHA-256 of a canonical dump of everything its
>   answers depend on. A `FaceSet` node of the graph refers to its solid by this id.

Open in VS Code: [docs/ARCHITECTURE.md:569](vscode://file/C:/Users/3agamawy/fieldgeom/docs/ARCHITECTURE.md:569)
<!-- context:end -->

## Connections
- [[Leaf-level instructions the tape is made of whole leaves, not arithmetic]] - `references` [EXTRACTED]
- [[MinRange and MaxRange take a contiguous run of leaves (assembly occurrences, stock moves)]] - `references` [EXTRACTED]
- [[Module compile (fgcompile) lowering a graph to a program (tape)]] - `references` [INFERRED]
- [[One interface for every leaf leaf_eval and leaf_range]] - `references` [EXTRACTED]
- [[Ties are broken by the lower leaf index, and inside a face set by the lower face index]] - `references` [EXTRACTED]
- [[Transforms are folded into leaves, so evaluation never walks a transform stack]] - `references` [EXTRACTED]
- [[docsARCHITECTURE]] - `references` [EXTRACTED]

#graphify/concept #graphify/EXTRACTED #community/Community_204
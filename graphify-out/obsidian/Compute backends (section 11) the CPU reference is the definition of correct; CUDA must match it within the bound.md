---
source_file: "docs/ARCHITECTURE.md"
type: "rationale"
community: "Community 9"
location: "L980"
tags:
  - graphify/rationale
  - graphify/EXTRACTED
  - community/Community_9
---

# Compute backends (section 11): the CPU reference is the definition of correct; CUDA must match it within the bound

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[docsARCHITECTURE|docs/ARCHITECTURE.md]] › Architecture › 7. Spatial cache › 7.5 GPU bricks and local frames (P3)
> Built in step 4 for one solid (`brep/bricks.h`, `gpu/brick_engine.h`): measured on five public
> parts, every stated bound is below 0.001 mm (`reports/STEP4.md`; `DECISIONS.md`, G1 to G9).

Open in VS Code: [docs/ARCHITECTURE.md:981](vscode://file/C:/Users/3agamawy/fieldgeom/docs/ARCHITECTURE.md:981)
<!-- context:end -->

## Connections
- [[CPU float64 reference first; the GPU must match it within the stated bound]] - `references` [INFERRED]
- [[Deterministic, seeded, no hidden global state]] - `references` [INFERRED]
- [[Module gpu (fggpu, P3) CUDA backend]] - `references` [EXTRACTED]
- [[N8 the GPU backend is CUDA 12.x behind the backend interface]] - `semantically_similar_to` [INFERRED]
- [[The fourteen positions that needed approval]] - `references` [EXTRACTED]
- [[Where the GPU runs for customers (not decided) workstation, hosted, customer server, WebGPU]] - `references` [EXTRACTED]
- [[docsARCHITECTURE]] - `references` [EXTRACTED]

#graphify/rationale #graphify/EXTRACTED #community/Community_9
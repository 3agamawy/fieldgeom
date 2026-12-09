---
source_file: "docs/ARCHITECTURE.md"
type: "concept"
community: "Community 168"
location: "L718"
tags:
  - graphify/concept
  - graphify/EXTRACTED
  - community/Community_168
---

# Ranges (section 6.3): the leaf's own range intersected with the centre value plus or minus the rate bound

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[docsARCHITECTURE|docs/ARCHITECTURE.md]] › Architecture › 5. From graph to program
> - **One interface for every leaf.** The evaluator, the cache, the witness check and the queries use
>   only `leaf_eval` and `leaf_range`. An imported solid goes through the same code paths as a
>   sphere. This is the brief's requirement that a face set "support the same leaf interface as
>   primitives".

Open in VS Code: [docs/ARCHITECTURE.md:718](vscode://file/C:/Users/3agamawy/fieldgeom/docs/ARCHITECTURE.md:718)
<!-- context:end -->

## Connections
- [[Barbier et al. 2025 Lipschitz Pruning of primitive-based SDFs]] - `cites` [EXTRACTED]
- [[Evaluation API (section 6) Sample with value, error_bound, gradient, PatchId and Status]] - `references` [EXTRACTED]
- [[Face hierarchy (a BVH per solid), nearest-first point query and ranges over a box]] - `references` [EXTRACTED]
- [[GPU bricks and local frames (P3) data is re-expressed relative to the brick origin in float64, then rounded to FP32]] - `references` [EXTRACTED]
- [[Galin et al. 2020 Segment Tracing Using Local Lipschitz Bounds]] - `cites` [EXTRACTED]
- [[Mass properties as enclosures computed from ranges]] - `references` [EXTRACTED]

#graphify/concept #graphify/EXTRACTED #community/Community_168
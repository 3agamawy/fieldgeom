---
source_file: "docs/ARCHITECTURE.md"
type: "concept"
community: "Community 97"
location: "L718"
tags:
  - graphify/concept
  - graphify/EXTRACTED
  - community/Community_97
---

# Ranges (section 6.3): the leaf's own range intersected with the centre value plus or minus the rate bound

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[docsARCHITECTURE|docs/ARCHITECTURE.md]] › Architecture › 6. Evaluation API › 6.1 Results
> | Status | Promise |
> |---|---|
> | unknown | no distance is promised. The sign of `value` is meaningful only when `abs(value) > error_bound`. An infinite `error_bound` means that not even the sign is known, which is what a point near a bound-only face returns (section 4.6) |

Open in VS Code: [docs/ARCHITECTURE.md:718](vscode://file/C:/Users/3agamawy/fieldgeom/docs/ARCHITECTURE.md:718)
<!-- context:end -->

## Connections
- [[Barbier et al. 2025 Lipschitz Pruning of primitive-based SDFs]] - `cites` [EXTRACTED]
- [[Evaluation API (section 6) Sample with value, error_bound, gradient, PatchId and Status]] - `references` [EXTRACTED]
- [[Face hierarchy (a BVH per solid), nearest-first point query and ranges over a box]] - `references` [EXTRACTED]
- [[GPU bricks and local frames (P3) data is re-expressed relative to the brick origin in float64, then rounded to FP32]] - `references` [EXTRACTED]
- [[Galin et al. 2020 Segment Tracing Using Local Lipschitz Bounds]] - `cites` [EXTRACTED]
- [[Mass properties as enclosures computed from ranges]] - `references` [EXTRACTED]

#graphify/concept #graphify/EXTRACTED #community/Community_97
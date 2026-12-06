---
source_file: "docs/ARCHITECTURE.md"
type: "concept"
community: "CAM, CMM and Queries"
location: "L681"
tags:
  - graphify/concept
  - graphify/EXTRACTED
  - community/CAM_CMM_and_Queries
---

# Certify::Exact: a failed check escalates to a branch-and-bound closest-point search

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[docsARCHITECTURE|docs/ARCHITECTURE.md]] › Architecture › 6. Evaluation API › 6.1 Results
> | Status | Promise |
> |---|---|
> | certified | `abs(value - d) <= error_bound` |
> | bound-only | `d` has the sign of `value`, and `abs(d) >= abs(value) - error_bound`. Nothing is promised about how much larger `abs(d)` is |
> | unknown | no distance is promised. The sign of `value` is meaningful only when `abs(value) > error_bound`. An infinite `error_bound` means that not even the sign is known, which is what a point near a bound-only face returns (section 4.6) |

Open in VS Code: [docs/ARCHITECTURE.md:681](vscode://file/C:/Users/3agamawy/fieldgeom/docs/ARCHITECTURE.md:681)
<!-- context:end -->

## Connections
- [[Snyder 1992 Interval Analysis for Computer Graphics]] - `cites` [EXTRACTED]
- [[The witness check a bound becomes a certified distance when the siblings are tested at the closest point]] - `references` [EXTRACTED]

#graphify/concept #graphify/EXTRACTED #community/CAM_CMM_and_Queries
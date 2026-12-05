---
source_file: "docs/specs/P2.md"
type: "concept"
community: "P2 Pass Criteria"
location: "L152"
tags:
  - graphify/concept
  - graphify/EXTRACTED
  - community/P2_Pass_Criteria
---

# P2 criterion 12: face and instance identity equals the brute-force nearest face

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[specsP2|docs/specs/P2.md]] › P2 specification: B-rep to field, CPU float64 reference › 8. Proposed pass criteria
> | # | Criterion | In plain language | Pass |
> |---|---|---|---|
> | 12 | Face and instance identity | the face reported is the nearest face | equal to the brute-force nearest face wherever nearest and second nearest differ by more than the sampling margin; occurrence ids correct in the assembly: zero failures |

Open in VS Code: [docs/specs/P2.md:152](vscode://file/C:/Users/3agamawy/fieldgeom/docs/specs/P2.md:152)
<!-- context:end -->

## Connections
- [[P2 pass criteria (22 checks)]] - `references` [EXTRACTED]
- [[Persistent identity (patch_id) each surface patch maps back to its face and assembly instance]] - `references` [INFERRED]

#graphify/concept #graphify/EXTRACTED #community/P2_Pass_Criteria
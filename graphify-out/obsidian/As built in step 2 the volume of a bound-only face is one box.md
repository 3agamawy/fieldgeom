---
source_file: "docs/ARCHITECTURE.md"
type: "concept"
community: "Community 356"
location: "L498"
tags:
  - graphify/concept
  - graphify/INFERRED
  - community/Community_356
---

# As built in step 2: the volume of a bound-only face is one box

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[docsARCHITECTURE|docs/ARCHITECTURE.md]] › Architecture › 4. Imported B-rep: the face-set leaf › 4.5 The tolerance of the file, and the error bound
> - `tau` is stored with the leaf. Every sample's `error_bound` includes `2 x tau`: once because the
>   file's edge curves may be that far off the surface, and once because two neighbouring faces may
>   disagree by that much about where their common boundary runs. This is my own derivation
>   (`docs/specs/P2.md`, section 3), checked by tests that perturb a file by a known amount.

Open in VS Code: [docs/ARCHITECTURE.md:498](vscode://file/C:/Users/3agamawy/fieldgeom/docs/ARCHITECTURE.md:498)
<!-- context:end -->

## Connections
- [[F1 a bound-only face is kept as one box; a B-spline surface's numbers are not validated before P5]] - `references` [INFERRED]

#graphify/concept #graphify/INFERRED #community/Community_356
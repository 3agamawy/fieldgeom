---
source_file: "docs/ARCHITECTURE.md"
type: "concept"
community: "Community 133"
location: "L669"
tags:
  - graphify/concept
  - graphify/EXTRACTED
  - community/Community_133
---

# What each status promises: certified, bound-only, unknown

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[docsARCHITECTURE|docs/ARCHITECTURE.md]] › Architecture › 4. Imported B-rep: the face-set leaf › 4.6 Faces that cannot be evaluated exactly yet
> - Otherwise the magnitude returned is the smaller of `u` and `l`, which is still a lower bound on
>   the true distance. The sign cannot be certified, so the status is `unknown` and the error bound
>   is infinite.

Open in VS Code: [docs/ARCHITECTURE.md:491](vscode://file/C:/Users/3agamawy/fieldgeom/docs/ARCHITECTURE.md:491)

Groups it belongs to:

- How a certified distance is produced: exact leaves, the witness check, the tolerance term and outward-rounded intervals: with [[The face-set leaf (section 4) an imported solid is one leaf with the exact distance to its trimmed faces]], [[The witness check a bound becomes a certified distance when the siblings are tested at the closest point]], [[The tolerance of the file is measured on import and 2 x tau is part of every error bound]], [[Floating point (section 6.4) float64, no fast-math, outward rounding with nextafter, degenerate intervals]]
<!-- context:end -->

## Connections
- [[Evaluation API (section 6) Sample with value, error_bound, gradient, PatchId and Status]] - `references` [EXTRACTED]
- [[Faces that cannot be evaluated exactly yet are kept as bound-only faces with a certified bounding volume]] - `references` [EXTRACTED]
- [[Pei 2026 Witnessed Boolean Contracts (preprint)]] - `conceptually_related_to` [EXTRACTED]

#graphify/concept #graphify/EXTRACTED #community/Community_133
---
source_file: "docs/specs/C1.md"
type: "concept"
community: "Assembly Representation Mapping"
location: "L87"
tags:
  - graphify/concept
  - graphify/EXTRACTED
  - community/Assembly_Representation_Mapping
---

# Brute-force reference: surface samples are kept only where the composite field changes sign

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[specsC1|docs/specs/C1.md]] › C1 specification (formerly M1): closed-form cusp test and property tests › Property tests
> **Brute-force reference.** For each scene the surface of every primitive is sampled on a grid of
> spacing `h`. A sample is kept only if the composite field changes sign across it (evaluated a small
> step `delta` either side along the primitive's normal), which proves a true boundary point lies
> within `delta`. For a query point `p`, `d_up(p)` is the smallest distance to a kept sample plus
> `delta`. This is a rigorous upper bound on the true distance, and it is within `h + delta` of it.

Open in VS Code: [docs/specs/C1.md:87](vscode://file/C:/Users/3agamawy/fieldgeom/docs/specs/C1.md:87)
<!-- context:end -->

## Connections
- [[Brute-force reference sizes spacing 0.02 mm, 100 scenes of 200 points, 100,000 points per imported model]] - `references` [INFERRED]
- [[Property tests on random scenes of two to eight primitives]] - `references` [EXTRACTED]

#graphify/concept #graphify/EXTRACTED #community/Assembly_Representation_Mapping
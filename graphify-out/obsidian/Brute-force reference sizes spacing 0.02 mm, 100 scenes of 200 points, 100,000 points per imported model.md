---
source_file: "docs/specs/TEST_PLAN.md"
type: "concept"
community: "Assembly Representation Mapping"
location: "L87"
tags:
  - graphify/concept
  - graphify/EXTRACTED
  - community/Assembly_Representation_Mapping
---

# Brute-force reference sizes: spacing 0.02 mm, 100 scenes of 200 points, 100,000 points per imported model

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[specsTEST_PLAN|docs/specs/TEST_PLAN.md]] › Test plan
> **Brute-force reference, sizes**
>
> Proposed for the full tier, for scenes of primitives and for imported models alike: model extent
> about 4 to 10 mm, surface sample spacing `h` = 0.02 mm, sign-check step `delta` = 1e-6 mm, at least
> 100 random Boolean scenes with 200 query points each, and at least 100,000 query points per
> imported model for the sign test. The quick tier uses a tenth of that. These sizes are estimates of
> what fits the budget and will be fixed, with measured run times, when the tests are written.
>

Open in VS Code: [docs/specs/TEST_PLAN.md:87](vscode://file/C:/Users/3agamawy/fieldgeom/docs/specs/TEST_PLAN.md:87)
<!-- context:end -->

## Connections
- [[Brute-force reference surface samples are kept only where the composite field changes sign]] - `references` [INFERRED]
- [[specsTEST_PLAN]] - `references` [EXTRACTED]

#graphify/concept #graphify/EXTRACTED #community/Assembly_Representation_Mapping
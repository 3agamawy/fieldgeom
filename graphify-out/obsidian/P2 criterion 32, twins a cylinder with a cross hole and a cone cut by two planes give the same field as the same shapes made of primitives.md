---
source_file: "docs/specs/P2.md"
type: "concept"
community: "Community 238"
location: "L285"
tags:
  - graphify/concept
  - graphify/EXTRACTED
  - community/Community_238
---

# P2 criterion 32, twins: a cylinder with a cross hole and a cone cut by two planes give the same field as the same shapes made of primitives

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[specsP2|docs/specs/P2.md]] › P2 specification: B-rep to field, CPU float64 reference › 12. Pass criteria for part 2d
> | # | Criterion | In plain language | Pass |
> |---|---|---|---|
> | 32 | Twins | a whole solid gives the same field as the same shape made of primitives | a cylinder with a cross hole (B-spline edges) and a cone cut by two planes (a hyperbola and a parabola edge), each as a STEP fixture and as a shape of our own primitives: at 100,000 seeded points the side is the same wherever the point is farther from the surface than the model's stated bound, and the two dist …

Open in VS Code: [docs/specs/P2.md:285](vscode://file/C:/Users/3agamawy/fieldgeom/docs/specs/P2.md:285)
<!-- context:end -->

## Connections
- [[Criterion 32 passes 20 models at 100,000 points each; the cross hole's bound is 6.16e-5 mm for a measured gap of 1.54e-5 mm, the cut cone's 1.87e-12 mm]] - `references` [EXTRACTED]
- [[Pass criteria 30 to 35 for part 2d, confirmed on 2026-12-06]] - `references` [EXTRACTED]

#graphify/concept #graphify/EXTRACTED #community/Community_238
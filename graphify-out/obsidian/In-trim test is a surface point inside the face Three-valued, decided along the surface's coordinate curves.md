---
source_file: "docs/ARCHITECTURE.md"
type: "concept"
community: "Community 168"
location: "L328"
tags:
  - graphify/concept
  - graphify/EXTRACTED
  - community/Community_168
---

# In-trim test: is a surface point inside the face? Three-valued, decided along the surface's coordinate curves

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[docsARCHITECTURE|docs/ARCHITECTURE.md]] › Architecture › 4. Imported B-rep: the face-set leaf › 4.2 Distance to one trimmed face
> Both terms use points that are really on the face, so the result is never below the true distance.
> The true closest point is always among the candidates, so it is never above it either, apart from
> rounding and the two terms that sections 4.3 and 4.5 add to the error bound. This is my own
> derivation. The tests in section 4.11 are what make it usable.

Open in VS Code: [docs/ARCHITECTURE.md:328](vscode://file/C:/Users/3agamawy/fieldgeom/docs/ARCHITECTURE.md:328)
<!-- context:end -->

## Connections
- [[As built in part 2d edges on B-spline curves, hyperbolas and parabolas; a crossing counts only when it is certain; known places on spheres and tori come from the nearest boundary point; three_0fa2389e]] - `references` [EXTRACTED]
- [[Bao, Shen, Wang 2025 Point Containment Queries on Trimmed Surfaces]] - `cites` [EXTRACTED]
- [[Distance to one trimmed face the interior term (foot points) and the boundary term (edges)]] - `references` [EXTRACTED]
- [[N13 the in-trim test is three-valued (inside, outside, undecided), computed on intervals]] - `semantically_similar_to` [INFERRED]
- [[P2 criterion 11 the in-trim test against the slow method]] - `references` [INFERRED]
- [[The face-set leaf (section 4) an imported solid is one leaf with the exact distance to its trimmed faces]] - `references` [EXTRACTED]
- [[The face-set leaf is built in ten steps, each with its tests first]] - `references` [INFERRED]
- [[What the reading changed, and what each source contributed (section 15)]] - `references` [EXTRACTED]
- [[Why small errors in the in-trim test are harmless delta is added to the error bound]] - `references` [EXTRACTED]

#graphify/concept #graphify/EXTRACTED #community/Community_168
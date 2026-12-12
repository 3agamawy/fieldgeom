---
source_file: "docs/ARCHITECTURE.md"
type: "concept"
community: "Community 2"
location: "L541"
tags:
  - graphify/concept
  - graphify/EXTRACTED
  - community/Community_2
---

# Freeform faces (P5): certified branch-and-bound over the parameter domain, after Snyder 1992

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[docsARCHITECTURE|docs/ARCHITECTURE.md]] › Architecture › 4. Imported B-rep: the face-set leaf › 4.6 Faces that cannot be evaluated exactly yet
> As built in part 2d: a face is no longer bound-only because of a B-spline, hyperbola or parabola
> edge. What remains is an edge whose curve is refused: a B-spline curve above degree 16, with a
> weight that is not positive, with knots that decrease, or without its data. The diagnostic names
> the reason ("an edge of it ..."). A refused curve whose numbers are sound is boxed by its control
> points and its face is bound-only. One whose numbers are not sound has no box: on a sphere or a
> torus the surface bounds the face, on a plane, cylinder or cone the face counts as unbounded and
> the whole solid has no answer (`DECISIONS.md`, E7).

Open in VS Code: [docs/ARCHITECTURE.md:541](vscode://file/C:/Users/3agamawy/fieldgeom/docs/ARCHITECTURE.md:541)
<!-- context:end -->

## Connections
- [[C1 cusp test and sweep tests]] - `references` [EXTRACTED]
- [[Johnson, Cohen 2005 Distance Extrema for Spline Models Using Tangent Cones]] - `cites` [EXTRACTED]
- [[P5 freeform faces (trimmed B-spline surfaces with certified lower bounds)]] - `references` [EXTRACTED]
- [[Snyder 1992 Interval Analysis for Computer Graphics]] - `cites` [EXTRACTED]
- [[The face-set leaf (section 4) an imported solid is one leaf with the exact distance to its trimmed faces]] - `references` [EXTRACTED]
- [[What the reading changed, and what each source contributed (section 15)]] - `references` [EXTRACTED]

#graphify/concept #graphify/EXTRACTED #community/Community_2
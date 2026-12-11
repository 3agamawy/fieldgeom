---
source_file: "docs/ARCHITECTURE.md"
type: "concept"
community: "Community 168"
location: "L527"
tags:
  - graphify/concept
  - graphify/EXTRACTED
  - community/Community_168
---

# Assemblies: a union of Transform nodes over shared FaceSet nodes; touching parts report bound-only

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

Open in VS Code: [docs/ARCHITECTURE.md:527](vscode://file/C:/Users/3agamawy/fieldgeom/docs/ARCHITECTURE.md:527)
<!-- context:end -->

## Connections
- [[Assembly]] - `conceptually_related_to` [INFERRED]
- [[MinRange and MaxRange take a contiguous run of leaves (assembly occurrences, stock moves)]] - `references` [EXTRACTED]
- [[P2 criterion 18 assemblies, with contacts reported as bound-only]] - `references` [INFERRED]
- [[P6 hardening on real files]] - `references` [EXTRACTED]
- [[The face-set leaf (section 4) an imported solid is one leaf with the exact distance to its trimmed faces]] - `references` [EXTRACTED]
- [[The face-set leaf is built in ten steps, each with its tests first]] - `references` [INFERRED]
- [[The witness check a bound becomes a certified distance when the siblings are tested at the closest point]] - `references` [EXTRACTED]
- [[U6 ties on coincident and tangent surfaces are broken by index and reported as bound-only]] - `semantically_similar_to` [INFERRED]

#graphify/concept #graphify/EXTRACTED #community/Community_168
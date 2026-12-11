---
source_file: "docs/reports/P2.md"
type: "concept"
community: "Community 356"
location: "L444"
tags:
  - graphify/concept
  - graphify/EXTRACTED
  - community/Community_356
---

# Part 2d, weaker than asked and not built: a refused curve can cost the whole solid, one tolerance for a solid, the torus rule is my own argument, a near-degenerate hyperbola is refused, nothing compared with another CAD system

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[reportsP2|docs/reports/P2.md]] › Part 2d: edges on B-spline curves, hyperbolas and parabolas
> **Weaker than asked, and not built**
>
> - **A refused curve can cost the whole solid**, as said under criterion 34.
> - **One tolerance for a solid.** One bad edge widens the bound everywhere on its solid. A
>   tolerance for each edge is not built.
> - **The gap of a fitted curve is measured at sample points**, not proven, as for every other
>   edge.
> - **The rule that places a point of a torus by its nearest boundary point is my own argument.**
>   It is tested against the twins and the slow test, and against the ray count on the public
>   files, and has no outside reference.
> - **On spheres and tori the slow in-trim reference is the twin**, not a winding number, as in
>   part 2a. On the ball in bands it is a closed form, because the twin is a whole sphere and
>   cannot tell its three faces apart.
> - **A hyperbola that is all but two lines is refused**, as said under criterion 33.
> - **Not verified:** nothing here was compared with another CAD system (question A5). Done after
>   the part, below.
>

Open in VS Code: [docs/reports/P2.md:444](vscode://file/C:/Users/3agamawy/fieldgeom/docs/reports/P2.md:444)
<!-- context:end -->

## Connections
- [[A5 an independent check against Open CASCADE, in tests only Recommendation yes]] - `references` [EXTRACTED]
- [[E11 the tolerance of a solid stays one number; one fitted edge that misses its surface by 0.05 mm widens the bound of the whole solid to about 0.1 mm; a tolerance for each edge is not built]] - `references` [EXTRACTED]
- [[E7 a refused curve with sound numbers is boxed by its control points and its faces answer bound-only; one without has no box, and on a plane, cylinder or cone the whole solid is left unanswered]] - `references` [EXTRACTED]

#graphify/concept #graphify/EXTRACTED #community/Community_356
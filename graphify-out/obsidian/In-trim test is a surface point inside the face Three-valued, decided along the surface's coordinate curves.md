---
source_file: "docs/ARCHITECTURE.md"
type: "concept"
community: "Community 150"
location: "L328"
tags:
  - graphify/concept
  - graphify/EXTRACTED
  - community/Community_150
---

# In-trim test: is a surface point inside the face? Three-valued, decided along the surface's coordinate curves

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[docsARCHITECTURE|docs/ARCHITECTURE.md]] › Architecture › 4. Imported B-rep: the face-set leaf
> **4.3 Is a surface point inside the face?**
>
> A foot point lies on the whole surface. Whether it lies inside the face is decided on the surface,
> by following a curve of the surface from the point and looking at where it crosses the boundary.
> The answer is one of three: inside, outside, or undecided. Comparisons are made on intervals, and
> an undecided point is known to be within a tiny, computed distance of the boundary.
> The curves used are the surface's own coordinate curves. Each is a line or a circle lying in a
> plane, and "where does this plane cut that edge" has a closed-form answer for line, circle and
> ellipse edges.
>
> | Surface | Path from the point | Decision |
> |---|---|---|
> | Plane | a straight ray in the plane | an odd number of crossings means inside |
> | Cylinder, cone | the straight line of the surface through the point (away from the apex for a cone) | an odd number of crossings means inside, because the face is bounded and the line is not |
> | Sphere | an arc of a great circle from the point to a place whose side is known. There is no far end to count from | the known places are found once, when the solid is prepared. An odd number of crossings on the way means the point is on the other side from the known place (as built in step 2; the first design read the side off the direction of the first edge crossed) |
> | Torus (P2: faces bounded by the torus's own coordinate circles) | none needed | the face is a rectangle in the torus's two angles, so the test is two interval checks |
>
> The classic failure of such tests is a path that passes through a vertex or runs along an edge.
> Three rules prevent it:
>
> - The position of a vertex on the surface is computed once and shared by the edges that meet
>   there, and spans are half-open. The two edges at a vertex therefore can never both claim a
>   crossing, or both miss it.
> - An edge that lies along the path is not a crossing.
> - A path that touches the boundary without crossing it changes the count by two or by zero. Either
>   leaves the answer unchanged.
>
> **Why small errors here are harmless (my own argument).** Suppose the test can be wrong only for
> points within a distance `delta` of the face's boundary. A foot point wrongly accepted is then
> within `delta` of a real boundary point, so the result is at most `delta` too small. A foot point
> wrongly rejected is within `delta` of a boundary point that the boundary term does find, so the
> result is at most `delta` too large. So `delta` is added to the error bound, and no decision near
> the boundary has to be exact. `delta` is the computed width of the undecided band, plus the file's
> tolerance where the boundary itself is uncertain (section 4.5).
>
> Bao 2025 treats the same question in the surface's parameter domain with winding numbers, unrolling
> cylinders and tori onto the plane. A slow winding-number computation of that kind is the
> independent method the P2 tests compare this one with.
>
> What P2 supports: on planes, cylinders, cones and spheres, any loops whose edges are lines, circles
> and ellipses. On tori, faces bounded by the torus's own coordinate circles, which is the usual
> fillet patch. Anything else is not guessed at. The face becomes bound-only and is listed.
>
> **A cone face that holds its apex with nothing there.** Some exporters write the side of a cone
> with the base circle as its only boundary: the face runs to the tip, and no vertex or edge marks
> it. Plane, cylinder and cone faces otherwise stay within the hull of their edges, and this is the
> one exception. At the apex every straight line of the cone starts, so the in-trim test follows one
> of three fixed ones and takes the first that can be decided. The check against real files found
> this case (fixture `cone_bare_apex.stp`).
>
> **The box of a face** (`plans/VIEWER_FIXES.md`, item 1) is the box of its edges: of the stretch
> each edge covers, never of its whole curve, since a short edge on a long ellipse was found to give
> a box metres tall. A cylinder or a cone face is also cut down to the band of its surface between
> its lowest and highest boundary point. The box takes in the apex of a cone only when the apex may
> belong to the face. That is decided once, when the solid is prepared: when the boundary keeps well
> clear of the apex and lies on one half of the cone, the apex belongs to the face exactly when the
> boundary goes around the axis an odd number of times, counted on pieces of the edges that each turn
> less than half a turn about the axis. The same answer serves the in-trim test for every point of
> the surface nearer to the apex than half that clearance (fixture `cone_two_cuts.stp`, whose cut
> takes the apex away). Otherwise the apex is taken in unless the in-trim test says for certain that
>
> *… 24 more lines in the source.*

Open in VS Code: [docs/ARCHITECTURE.md:329](vscode://file/C:/Users/3agamawy/fieldgeom/docs/ARCHITECTURE.md:329)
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

#graphify/concept #graphify/EXTRACTED #community/Community_150
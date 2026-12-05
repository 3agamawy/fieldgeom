---
source_file: "docs/ARCHITECTURE.md"
type: "concept"
community: "Face-Set Leaf and Numerics"
location: "L326"
tags:
  - graphify/concept
  - graphify/EXTRACTED
  - community/Face-Set_Leaf_and_Numerics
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
> | Sphere | a great circle through the point. There is no far end to count from | STEP orients every edge so that the face lies on its left. If the path leaves the face at its first crossing, the point is inside. If the circle does not meet the boundary, another great circle through the point is used, chosen to pass through a known boundary point |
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

Open in VS Code: [docs/ARCHITECTURE.md:326](vscode://file/C:/Users/3agamawy/fieldgeom/docs/ARCHITECTURE.md:326)
<!-- context:end -->

## Connections
- [[Bao, Shen, Wang 2025 Point Containment Queries on Trimmed Surfaces]] - `cites` [EXTRACTED]
- [[Distance to one trimmed face the interior term (foot points) and the boundary term (edges)]] - `references` [EXTRACTED]
- [[N13 the in-trim test is three-valued (inside, outside, undecided), computed on intervals]] - `semantically_similar_to` [INFERRED]
- [[P2 criterion 11 the in-trim test against the slow method]] - `references` [INFERRED]
- [[The face-set leaf (section 4) an imported solid is one leaf with the exact distance to its trimmed faces]] - `references` [EXTRACTED]
- [[The face-set leaf is built in ten steps, each with its tests first]] - `references` [INFERRED]
- [[What the reading changed, and what each source contributed (section 15)]] - `references` [EXTRACTED]
- [[Why small errors in the in-trim test are harmless delta is added to the error bound]] - `references` [EXTRACTED]

#graphify/concept #graphify/EXTRACTED #community/Face-Set_Leaf_and_Numerics
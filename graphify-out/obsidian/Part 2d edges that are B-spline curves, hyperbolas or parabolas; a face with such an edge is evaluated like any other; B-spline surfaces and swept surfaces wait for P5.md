---
source_file: "docs/specs/P2.md"
type: "concept"
community: "Community 258"
location: "L230"
tags:
  - graphify/concept
  - graphify/EXTRACTED
  - community/Community_258
---

# Part 2d: edges that are B-spline curves, hyperbolas or parabolas; a face with such an edge is evaluated like any other; B-spline surfaces and swept surfaces wait for P5

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[specsP2|docs/specs/P2.md]] › P2 specification: B-rep to field, CPU float64 reference
> **11. Part 2d: edges that are B-spline curves, hyperbolas or parabolas**
>
> Started on 2026-12-06 at your word. B-spline edge curves were decided as their own step with its
> own gate (`DECISIONS.md`, U20). Hyperbola and parabola edges join it by your word of the same day
> (`OPEN_QUESTIONS.md`, A8).
>
> **What changes for a user.** Today a face on a plain plane, cylinder, cone, sphere or torus is not
> evaluated when one of its edges is a B-spline, a hyperbola or a parabola, and results near it are
> "unknown". A hole drilled across a cylinder is the usual example. After 2d such a face is evaluated
> like any other: a distance with its bound, and a side. Faces on B-spline surfaces and on surfaces
> of revolution or extrusion stay as they are until P5.
>
> **What gets built.**
>
> 1. The reader takes `HYPERBOLA` and `PARABOLA` as curves of two new kinds. Their edges get a range,
>    and they are drawn, measured and reported like lines, circles and ellipses.
> 2. One form for all three kinds. When a solid is prepared, each such edge is turned once into
>    pieces of rational Bezier curves: a B-spline by inserting its knots, an arc of a hyperbola or a
>    parabola as one piece of degree 2, which is exact. The conversion runs in interval arithmetic,
>    so every piece encloses the curve the file states.
> 3. Three operations on those pieces, each a certified enclosure: the box of a piece, where it
>    passes through a plane (for the in-trim test), and its point nearest to a query point (for the
>    distance where the nearest feature is the edge). The last two are roots of a polynomial in
>    Bernstein form. They are separated by cutting the piece in halves and closed in on by the
>    interval Newton step, as `roots` does for the closed forms. Only add, subtract, multiply,
>    divide and square root are used, as in the rest of the kernel, so both compilers give the same
>    bits.
> 4. The face set takes such edges everywhere it takes a line, a circle or an ellipse: the in-trim
>    test counts their crossings, the distance uses their nearest point, the ray check keeps its
>    margin from them, and boxes come from their control points.
> 5. The gap of such an edge is measured: how far the curve runs from each of its two surfaces, at 16
>    places a piece, and how far its ends are from their vertices. It enters the bound like every
>    other gap of a file.
>
> **What the bound will be.** A B-spline edge in a file is its writer's approximation of the curve
> where two surfaces meet. Near such an edge the bound is therefore the measured gap between the
> curve and its surfaces, which the file's writer chose, and not rounding. Away from the edge the
> bound stays what it is for any face. The widest bound of each test model is reported.
>
> **Refused, and said:** a curve with a weight that is not positive, with knots that decrease, with
> a degree above 16, or without data. Its faces stay bound-only and a diagnostic names the reason.
>
> **Not in 2d.** B-spline surfaces, surfaces of revolution and of extrusion (P5). Composite curves,
> polylines and offset curves as the geometry of an edge. A proof of the gap: it is measured at
> sample points, as it is for every other edge today. Anything on the GPU.
>

Open in VS Code: [docs/specs/P2.md:230](vscode://file/C:/Users/3agamawy/fieldgeom/docs/specs/P2.md:230)
<!-- context:end -->

## Connections
- [[A8 what is not evaluated yet besides B-splines, measured on 1,588 public files hyperbola and parabola edges (36 files, in no plan item), surfaces of revolution (18, P5), faulty shells (66, P6_31302bce]] - `references` [EXTRACTED]
- [[E1 an edge on a B-spline curve, hyperbola or parabola is held as Bezier pieces whose control points are small boxes round the exact ones; nothing is fitted]] - `references` [EXTRACTED]
- [[Part 2d edges on B-spline curves, hyperbolas and parabolas; 364 of 364 tests pass on both compilers; criteria 30 to 35 pass]] - `references` [EXTRACTED]
- [[U20 B-spline edge curves are their own step right after step 2, behind its own gate and before step 3]] - `references` [EXTRACTED]

#graphify/concept #graphify/EXTRACTED #community/Community_258
---
source_file: "docs/DECISIONS.md"
type: "rationale"
community: "Community 261"
location: "L209"
tags:
  - graphify/rationale
  - graphify/EXTRACTED
  - community/Community_261
---

# E7: a refused curve with sound numbers is boxed by its control points and its faces answer bound-only; one without has no box, and on a plane, cylinder or cone the whole solid is left unanswered

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[docsDECISIONS|docs/DECISIONS.md]] › Decisions
> **Edges on B-spline curves, hyperbolas and parabolas, as built in part 2d**
>
> | # | Decision | Why | Cost to change |
> |---|---|---|---|
> | E1 | **Such an edge is held as Bezier pieces whose control points are small boxes round the exact ones** (`brep/bezier.h`). Nothing is fitted and nothing is replaced by a polyline | The pieces say exactly what the file's numbers say, so the edge adds no error of its own. The nearest point and the crossings with a plane are roots of a polynomial, and those are enclosed with certainty | Medium |
> | E2 | **A hyperbola is one rational piece of degree 2 in s = tanh(u / 2), a parabola one polynomial piece of degree 2.** Only add, subtract, multiply, divide and square root are used | The kernel's rule (N5): the same bits on every platform (criterion 35). No hyperbolic function is ever called | Cheap |
> | E3 | **A B-spline curve is evaluated up to degree 16** (`kMaxCurveDegree`). Above it, and when a weight is not positive, a knot decreases or the data is missing, the edge is refused with its own reason | The intervals widen with the degree, and the kernel is tested up to degree 11 (criterion 30). A curve that is refused is said, never guessed | Cheap: one constant, and the test's range with it |
> | E4 | **A crossing of a path with such an edge counts only when it is certain**: one simple root, strictly inside a piece. Places that are not certain are settled by the ends of the stretch (the parity of all crossings is the parity the two ends give), or the path answers "cannot tell" and another path is tried | The in-trim test counts crossings. A crossing counted wrongly is a confident wrong a …
> | E5 | **On a sphere or a torus, a face with such edges gets its known point from the boundary point nearest to a probe** (`side_by_nearest`): the probe is on the edge's left or right there. On a torus this is used only below 0.9 of the smaller of the tube's radius and the hole's | The older way needed a circle of the surface that the boundary certainly does not reach. The limit on a torus is the  …
> | E6 | **A torus face that is no rectangle in its two angles is tested with three rings** (circles round the axis at fixed tube angles). A point is carried along its tube circle to a ring, then along the ring to a known point, and the side changes with every crossing on the way. The rectangle reading is tried first | A cross hole or a cut gives torus faces whose boundary does not follow the torus' …
> | E7 | **A refused curve whose numbers are sound is boxed by its control points, whatever its degree, and its faces answer bound-only.** One whose numbers are not sound has no box: on a sphere or torus the surface itself bounds the face, on a plane, cylinder or cone nothing does, and the whole solid is left unanswered (`face_set.unbounded`) | A bound-only face is only true inside a box that certai …
> | E8 | **An edge keeps its own reason, and its face says "an edge of it ..." with it.** The test on real files adds up the faces not evaluated by reason | Never fail silently, and the next thing to build is read off the tally | Cheap |
> | E9 | **The parameter of a vertex on a closed B-spline curve is searched from every low point of a coarse sampling, not from the first one** (`parameter_of`) | Found by a public regression file: a vertex just before the seam was read as the start, both edges of a rim became the whole curve, and 31 points of one file had the wrong side. Our own fixture `sphere_bands_split_at_seam.stp` holds the ca …
> | E10 | **`brep.gap` says between which two entities the widest gap is** | A solid's tolerance is its widest gap. In real files that is often one fitted curve that misses its surface, and the file's line numbers show which | Cheap |
> | E11 | **The tolerance of a solid stays one number.** Every answer within about four times that of the surface is a band round zero, everywhere on the solid | Kept as built in 2a. Measured on public files: one fitted edge that misses its surface by 0.05 mm widens the bound of the whole solid to about 0.1 mm. A tolerance for each edge would keep it local. Not built | Medium |
> | E12 | **The test on real files reports two widest bounds: of all certified points, and of those whose side is known too** | A point can be certified with its side open: a surface point is certainly that near, so the value is zero give or take that distance. Those bounds are distances to the part, not errors, and hid the number that matters | Cheap |
> | E13 | **On a torus the probes are twelve fixed places and, besides, a short step to either side of the middle of every edge of the face** | Found by four public NIST files: a small patch of a rounded edge lay where from every fixed place the nearest boundary point was a corner, which says nothing, and 10 such faces stayed unevaluated. Our own fixture `torus_piece.stp` holds the case | Cheap |
> | E14 | **The table of what the test files must read as is one statement for each file** (`tests/data/step/expected_models.inc`, each entry the argument of a macro) | As one initializer it ran MSVC out of heap space (C1060) when the 51st file was added | Cheap |
> | E15 | **The test on real files counts why every face is not evaluated, by preparing each solid once more with room for all the words.** A scene keeps the words of 50 faces a file | Criterion 33 asks that no face is left out only because of an edge of these kinds. With 6,372 reasons not kept that could not be said | Cheap |
>

Open in VS Code: [docs/DECISIONS.md:210](vscode://file/C:/Users/3agamawy/fieldgeom/docs/DECISIONS.md:210)
<!-- context:end -->

## Connections
- [[As built in part 2d a face is bound-only for an edge only when its curve is refused; a refused curve without sound numbers leaves a plane, cylinder or cone face unbounded and its solid unanswered]] - `references` [EXTRACTED]
- [[Criterion 34 passes four spoiled files leave two faces bound-only with the reason named; on a flat face a curve without sound numbers leaves the whole solid unanswered]] - `references` [EXTRACTED]
- [[P2 criterion 34, refusals a negative weight, decreasing knots, a degree above the limit or missing data leave the faces bound-only with the reason named]] - `references` [EXTRACTED]
- [[Part 2d, weaker than asked and not built a refused curve can cost the whole solid, one tolerance for a solid, the torus rule is my own argument, a near-degenerate hyperbola is refused, nothin_347e2eb4]] - `references` [EXTRACTED]
- [[face_set_build.cpp]] - `rationale_for` [INFERRED]

#graphify/rationale #graphify/EXTRACTED #community/Community_261
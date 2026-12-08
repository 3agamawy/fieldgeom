---
source_file: "docs/specs/P2.md"
type: "concept"
community: "Community 271"
location: "L276"
tags:
  - graphify/concept
  - graphify/EXTRACTED
  - community/Community_271
---

# Pass criteria 30 to 35 for part 2d, confirmed on 2026-12-06

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[specsP2|docs/specs/P2.md]] › P2 specification: B-rep to field, CPU float64 reference
> **12. Pass criteria for part 2d**
>
> What must be true before part 2d counts as working. **Confirmed by you on 2026-12-06** (U22): it
> is built until all pass.
>
> | # | Criterion | In plain language | Pass |
> |---|---|---|---|
> | 30 | The curve kernel | the nearest point of such a curve, and where it passes through a plane, are enclosed | random B-spline curves of degree 1 to 11, with and without weights, and random arcs of hyperbolas and parabolas: at 100,000 seeded points the stated distance interval contains the distance found by a slow dense search, every time. With random planes: wherever the kernel says a crossing  …
> | 31 | In-trim | a point of a surface is on the right side of such an edge | on test faces of each of the five surfaces, bounded by such edges: the answer agrees with a slow point-in-outline test at 100,000 seeded points. "Cannot tell" is allowed and its share is reported. A confident wrong answer is a failure |
> | 32 | Twins | a whole solid gives the same field as the same shape made of primitives | a cylinder with a cross hole (B-spline edges) and a cone cut by two planes (a hyperbola and a parabola edge), each as a STEP fixture and as a shape of our own primitives: at 100,000 seeded points the side is the same wherever the point is farther from the surface than the model's stated bound, and the two dist …
> | 33 | Real files | more is answered and nothing gets worse | every public file, full tier: the two ways of finding the side disagree at 0 points; every file that is fully certified today still is; no face is left unevaluated only because an edge is of one of these three kinds, except the curves refused with a stated reason. The numbers of exact solids and of certified points before and after are  …
> | 34 | Refusals | what the kernel does not take is said | fixtures with a negative weight, with decreasing knots, with a degree above the limit, and with a curve that has no data: each leaves its faces bound-only with a diagnostic that names the reason, and nothing near them is answered wrongly (criterion 16 again) |
> | 35 | Same everywhere | both compilers, bit for bit | the stored digests of the new models are equal on MSVC and clang-cl; the whole suite, the format check and the layering check pass on both |
>
> Reported without a gate: the time of a query near a face with B-spline edges against a plain
> face; the widest certified bound on the public folders; and for your two own files only the shares
> of slice samples that are certified, bound-only and unknown, before and after.
>

Open in VS Code: [docs/specs/P2.md:276](vscode://file/C:/Users/3agamawy/fieldgeom/docs/specs/P2.md:276)
<!-- context:end -->

## Connections
- [[P2 criterion 30, the curve kernel the nearest point of such a curve and its crossings with a plane are enclosed, at 100,000 seeded points against a slow dense search]] - `references` [EXTRACTED]
- [[P2 criterion 31, in-trim a surface point is on the right side of such an edge; cannot tell is allowed, a confident wrong answer fails]] - `references` [EXTRACTED]
- [[P2 criterion 32, twins a cylinder with a cross hole and a cone cut by two planes give the same field as the same shapes made of primitives]] - `references` [EXTRACTED]
- [[P2 criterion 33, real files 0 sign disagreements, every fully certified file still is, no face left out only because of an edge of these kinds]] - `references` [EXTRACTED]
- [[P2 criterion 34, refusals a negative weight, decreasing knots, a degree above the limit or missing data leave the faces bound-only with the reason named]] - `references` [EXTRACTED]
- [[P2 criterion 35, same everywhere the stored digests of the new models are equal on MSVC and clang-cl]] - `references` [EXTRACTED]
- [[U22 part 2d started and its pass criteria 30 to 35 confirmed on 2026-12-06; hyperbola and parabola edges are read in it together with the B-spline edge curves]] - `references` [EXTRACTED]

#graphify/concept #graphify/EXTRACTED #community/Community_271
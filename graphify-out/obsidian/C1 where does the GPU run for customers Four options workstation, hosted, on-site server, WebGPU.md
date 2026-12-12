---
source_file: "docs/OPEN_QUESTIONS.md"
type: "concept"
community: "Community 380"
location: "L146"
tags:
  - graphify/concept
  - graphify/EXTRACTED
  - community/Community_380
---

# C1: where does the GPU run for customers? Four options: workstation, hosted, on-site server, WebGPU

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

**Why:** Recommendation: keep all four possible and decide after GATE 1 with measurements

> [!quote] [[docsOPEN_QUESTIONS|docs/OPEN_QUESTIONS.md]] › Open questions › A. Affecting Phase 1 results now
> - Where nothing is unread and no shell fault is reported, every point was certified: 1,195 of 1,195
>   files. One more file of that group is a test file with an edge that has no curve.
> - **Hyperbola and parabola edges** (a plane cutting a cone): 36 files. `specs/P1.md` lists them as
>   unsupported and no plan item reads them. **Answered on 2026-12-06: yes, read them in part 2d
>   together with the B-spline edge curves.** The estimate for them is to be given at the 2d gate.
> - Surfaces of revolution: 18 files. **Read since 2026-12-08**, like surfaces of extrusion and
>   B-spline surfaces (`reports/FREEFORM.md`).
> - Shells reported as faulty (not closed, more than two faces on an edge, faces that disagree about
>   the outside, loops that do not close): 66 files, 64 of them in the BenchCAD set. Examined on
>   2026-12-08 for the 62 that give no side in the comparison with Open CASCADE, see A10.
> - Not solids, and not converted by design: wireframe in 20 files, meshes in 16, surface models and
>   open shells in 14. **Decided on 2026-12-06: not now.** They are added afterwards only if a part
>   of yours needs one. What each would involve was told to you in chat that day: a mesh needs a
>   decision on what its error bound means, a sheet needs a decision on how to say "no inside" (or a
>   thickness), wireframe has no field.
> - Share of points certified, by the first cause that applies to a file: a shell fault or a gap
>   warning 38.8% (103 files), a kind that is not supported 21.4% (118), B-spline surfaces 32.8%
>   (64), B-spline edge curves and nothing else 14.0% (104). All files together: 81.8% certified,
>   18.0% unknown, 0.2% bound-only.

Open in VS Code: [docs/OPEN_QUESTIONS.md:146](vscode://file/C:/Users/3agamawy/fieldgeom/docs/OPEN_QUESTIONS.md:146)
<!-- context:end -->

## Connections
- [[Consumer cards run float64 at 132 to 164 speed; the H200 runs it at half speed and could run the float64 reference directly]] - `conceptually_related_to` [INFERRED]
- [[Deliberately left open (section 16)]] - `references` [EXTRACTED]
- [[GATE 1 stop after P6 for the review of Phase 1]] - `references` [EXTRACTED]
- [[Where the GPU runs for customers (not decided) workstation, hosted, customer server, WebGPU]] - `semantically_similar_to` [INFERRED]
- [[Where the GPU runs for customers is not decided]] - `references` [INFERRED]
- [[docsOPEN_QUESTIONS]] - `references` [EXTRACTED]

#graphify/concept #graphify/EXTRACTED #community/Community_380
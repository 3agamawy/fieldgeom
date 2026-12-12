---
source_file: "README.md"
type: "concept"
community: "Community 36"
location: "L210"
tags:
  - graphify/concept
  - graphify/EXTRACTED
  - community/Community_36
---

# Building on Windows with tools/build.ps1

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[README|README.md]] › fieldgeom › Where fieldgeom sits
> **Next to other systems**
>
> | System | Kind | Strong at | What it leaves open for measuring and CAM, as far as we know |
> |---|---|---|---|
> | Open CASCADE, Parasolid | classical B-rep kernels | exact STEP topology and tolerances, with the face identity that GD&T and CAM refer to | queries on one or a few processor cores, Booleans that can fail, a separate tessellation for the display |
> | libfive, MPR, Fidget (Keeter) | implicit compilers | fast interval evaluation with pruned tapes: SIMD and a JIT on the processor, or the GPU | one anonymous function `f(x, y, z)`: no STEP reader, no face on an answer, nothing that tells an exact distance from a lower bound |
> | nTop | commercial implicit engineering | implicit modelling for many design variants: Booleans, fillets and large changes of parameters without repair. Its [platform page](https://www.ntop.com/platform/) lists STEP and Parasolid among its exports, besides STL, 3MF and meshes | that page names no bound on a query and no identity of imported CAD faces. Not examined further |
> | omega-core and unit gradient fields (Gradient Control Laboratories) | geometry as code, differentiable fields | programmatic authoring, differential geometry on fields, applications built on surface fields (LOOP, VEER). Its README names a certified interval evaluator | made for synthesis, differentiability and authoring by AI. Its README names no STEP or B-rep import and no face identity |
> | NeRF, 2D Gaussian splatting, neural SDFs | learned fields | rendering in real time on a GPU | statistical fits: no certified tolerance, edges blurred, no faces |
> | **fieldgeom, Implemented & Measured** | a field engine with identity and bounds | batches on the GPU with a stated bound and a status on every answer, STEP read without baking, a face on every answer, one kernel for probing, cuts, scan maps and simulations | the picture is a mesh and slow, cuts are straight moves on the processor only, and the largest parts do not fit the GPU's memory in one pie …
> | **fieldgeom, Planned / Roadmap** | | cuts on the GPU with culling at scale, playback of G-code, toolpaths, calibrated tools, certified G-code | not built: [[ROADMAP\|the roadmap]] |
>
> Only Open CASCADE was run here: in tests, and in the speed comparison above. The other rows are our
> reading of public material, not a review. For libfive and nTop the review that the brief asks for
> before any claim of a difference is still owed ([[docsOPEN_QUESTIONS|open questions]], D3). What
> was checked, and when, is in [[REFERENCES_1|docs/REFERENCES.md]].
>

Open in VS Code: [README.md:210](vscode://file/C:/Users/3agamawy/fieldgeom/README.md:210)
<!-- context:end -->

## Connections
- [[README]] - `references` [EXTRACTED]
- [[docsENVIRONMENT]] - `references` [EXTRACTED]
- [[toolsbuild.ps1]] - `references` [EXTRACTED]

#graphify/concept #graphify/EXTRACTED #community/Community_36
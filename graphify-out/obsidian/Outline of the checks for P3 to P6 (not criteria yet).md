---
source_file: "docs/specs/TEST_PLAN.md"
type: "concept"
community: "Assembly Representation Mapping"
location: "L101"
tags:
  - graphify/concept
  - graphify/EXTRACTED
  - community/Assembly_Representation_Mapping
---

# Outline of the checks for P3 to P6 (not criteria yet)

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[specsTEST_PLAN|docs/specs/TEST_PLAN.md]] › Test plan
> **Outline for P3 to P6**
>
> Not criteria yet. Each becomes a spec before its item starts.
>
> | Item | What will be checked |
> |---|---|
> | P3, GPU evaluation | A first CUDA kernel runs and matches the CPU. Every GPU result lies within its stated bound of the CPU reference result at the same point, on every test model and every available real file. Results with per-brick face lists are identical to results without. Face identity matches the CPU wherever the nearest and second nearest faces differ by more than the GPU's bound. The bu …
> | P4, upload and viewer | The brief's criterion: you upload your STEP file and can verify the geometry visually and numerically. Supporting checks: a probe through the service returns the same numbers as the engine API, bit for bit; upload, progress and cancel behave as specified; every listed viewer function works on the test models; unsupported entities are listed in the UI; `docs/RUNBOOK.md` ex …
> | P5, freeform faces | For trimmed B-spline faces: the lower bound is never violated against high-resolution brute force; converged results are within the requested tolerance; the status is bound-only until converged. A revolution or extrusion surface that is geometrically a cylinder, cone or plane gives the same values as the analytic kernel, within bounds. The faces that were bound-only in P2 ar …
> | P6, hardening | Every sample file loads and evaluates without crash or hang, within 16 GB. The report lists the entity types found, the unsupported ones, the share of certified, bound-only and unknown results per file, the contacts between assembly instances, and performance on assemblies with thousands of faces |
>

Open in VS Code: [docs/specs/TEST_PLAN.md:101](vscode://file/C:/Users/3agamawy/fieldgeom/docs/specs/TEST_PLAN.md:101)
<!-- context:end -->

## Connections
- [[B4 pass criteria for P3 to P6 go on without waiting while they stay within the test plan]] - `references` [EXTRACTED]
- [[P3 GPU evaluation]] - `references` [EXTRACTED]
- [[P4 upload and viewer, the first client of the engine API]] - `references` [EXTRACTED]
- [[P5 freeform faces (trimmed B-spline surfaces with certified lower bounds)]] - `references` [EXTRACTED]
- [[P6 hardening on real files]] - `references` [EXTRACTED]
- [[specsTEST_PLAN]] - `references` [EXTRACTED]

#graphify/concept #graphify/EXTRACTED #community/Assembly_Representation_Mapping
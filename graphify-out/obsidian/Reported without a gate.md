---
source_file: "docs/reports/P2.md"
type: "document"
community: "Expected Edge Data"
location: "L82"
tags:
  - graphify/document
  - graphify/EXTRACTED
  - community/Expected_Edge_Data
---

# Reported without a gate

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[reportsP2|docs/reports/P2.md]] › P2 report, part 2a: an imported file as a field, `fg probe`, slices in `fg view`
> **Reported without a gate**
>
> Measured with `fg_bench` (MSVC, one thread, 20,000 seeded points in and around the model's box):
>
> | Model | Time per point | Load | Certified | Widest certified bound |
> |---|---|---|---|---|
> | bracket | 28.3 microseconds | 1.1 ms | 100% | 1.64e-12 mm |
> | assembly (`assembly_nauo.stp`) | 92.5 microseconds | 1.2 ms | 99.8% | 3.11e-12 mm |
>
> Peak memory of the benchmark process: 7.5 MB. This is the float64 reference evaluator, which
> computes on intervals. It is the yardstick the GPU must match (P3), not the fast path.
>
> Other measurements: closest point found at 1,999 of 2,000 points (1 not certified). Slices: 11,931
> samples in 9 slices of the assembly and 12,423 of the bracket with a B-spline face, each equal to
> its probe bit for bit. A page with slices is about 1.4 to 1.9 MB.
>

Open in VS Code: [docs/reports/P2.md:82](vscode://file/C:/Users/3agamawy/fieldgeom/docs/reports/P2.md:82)
<!-- context:end -->

## Connections
- [[P2 report, part 2a an imported file as a field, `fg probe`, slices in `fg view`]] - `contains` [EXTRACTED]

#graphify/document #graphify/EXTRACTED #community/Expected_Edge_Data
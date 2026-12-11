---
source_file: "README.md"
type: "concept"
community: "Community 280"
location: "L88"
tags:
  - graphify/concept
  - graphify/EXTRACTED
  - community/Community_280
---

# Step 1 done: fg inspect, fg view and the engine API

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[README|README.md]] › fieldgeom › Where fieldgeom sits › What is new: four points
> - *Implemented & Measured:* the float64 reference encloses every value in outward-rounded
>   intervals, and its largest error bound on the test models is 1.87e-12 mm. On the GPU the largest
>   stated error on five public parts is 0.00065 mm, and 0 of 2,000,000 checked points are wrong
>   ([[reportsSTEP4|step 4]]). A bound becomes a certified distance only through a witness
>   check ([[docsARCHITECTURE|architecture]], section 6.2). For parts designed here the distance
>   is exact at all 6,000 test points of four designs, where the plain formula was exact at 4,412 to
>   5,938 ([[DESIGNS|designs]]). Rounding with a chosen direction is behind one
>   header for the processor and the GPU: of 1,000,000 seeded ranges per operation and number type,
>   none fails to hold the exact result on either (#3, [[reportsSTEPS_1_TO_7|report]]).
> - *Planned / Roadmap (Modelled, not yet measured):* the engine's GPU kernels using that header,
>   with interval gradients (#18) and the exact distance through every Boolean cut, offsets
>   included (#19), and scan read-outs split by status (#9).

Open in VS Code: [README.md:88](vscode://file/C:/Users/3agamawy/fieldgeom/README.md:88)
<!-- context:end -->

## Connections
- [[Engine_1]] - `references` [EXTRACTED]
- [[README]] - `references` [EXTRACTED]
- [[inspect()]] - `references` [EXTRACTED]
- [[reportsP1]] - `references` [EXTRACTED]
- [[view()]] - `references` [EXTRACTED]

#graphify/concept #graphify/EXTRACTED #community/Community_280
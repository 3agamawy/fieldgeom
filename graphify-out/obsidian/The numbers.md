---
source_file: "docs/reports/STEP4.md"
type: "document"
community: "Community 224"
location: "L13"
tags:
  - graphify/document
  - graphify/EXTRACTED
  - community/Community_224
---

# The numbers

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[reportsSTEP4|docs/reports/STEP4.md]] › Step 4: the GPU speed check
> **The numbers**
>
> Million points a second, GTX 1080 against i7-8700K (12 threads), 16 million points a run. Each
> cell: scattered / slices.
>
> | Part (faces) | Reference | Bricks on the CPU | Card only | With transfers | With everything | Card against CPU, everything counted |
> |---|---|---|---|---|---|---|
> | `nist_ctc_04_asme1_rd` (517) | 0.165 / 0.175 | 27.3 / 40.8 | 97.8 / 577.8 | 69.9 / 171.6 | 61.6 / 129.4 | 2.4x / 3.4x |
> | `nist_ctc_02_asme1_rc` (663) | 0.098 / 0.100 | 14.9 / 25.7 | 59.6 / 479.0 | 48.0 / 162.0 | 18.9 / 22.0 | 1.9x / 1.7x |
> | `t5hard_sprocket_U_a_orig` (2,924) | 0.198 / 0.201 | 25.1 / 38.7 | 91.8 / 567.8 | 66.8 / 170.0 | 66.4 / 167.2 | 2.7x / 4.3x |
> | `t3med_double_simplex_sprocket_gt` (1,626) | 0.105 / 0.106 | 30.6 / 49.8 | 114.7 / 832.7 | 78.1 / 188.4 | 77.5 / 185.0 | 2.5x / 3.7x |
> | `grooved_shaft` (753) | 0.051 / 0.050 | 4.46 / 5.02 | 17.3 / 330.4 | 16.2 / 141.0 | 16.2 / 139.4 | 3.6x / 27.8x |
>
> "Bricks on the CPU" is without the points that go back. The last column counts them on both sides.
>
> The build times below are those of step 4. Step 5 replaced the builder (`STEP5.md`).
>
> | Part | Build | Memory | Back to the reference | Largest stated error | Gaps in the file |
> |---|---|---|---|---|---|
> | `nist_ctc_04_asme1_rd` | 9.9 s | 334 MB | 0.009% / 0.012% | 6.5e-4 mm | 2.9e-4 mm |
> | `nist_ctc_02_asme1_rc` | 20.5 s | 1,254 MB | 0.30% / 0.38% | 5.3e-4 mm | 7.7e-2 mm |
> | `t5hard_sprocket_U_a_orig` | 8.2 s | 232 MB | 0 / 0 | 2.0e-4 mm | 6.1e-5 mm |
> | `t3med_double_simplex_sprocket_gt` | 7.0 s | 216 MB | 0 / 0 | 2.3e-4 mm | 2.6e-3 mm |
> | `grooved_shaft` | 63.0 s | 2,582 MB | 0 / 0 | 2.5e-4 mm | 7.4e-12 mm |
>

Open in VS Code: [docs/reports/STEP4.md:13](vscode://file/C:/Users/3agamawy/fieldgeom/docs/reports/STEP4.md:13)
<!-- context:end -->

## Connections
- [[Step 4 the GPU speed check_1]] - `contains` [EXTRACTED]

#graphify/document #graphify/EXTRACTED #community/Community_224
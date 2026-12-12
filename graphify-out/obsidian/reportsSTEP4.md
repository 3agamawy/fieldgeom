---
source_file: "docs/reports/STEP4.md"
type: "document"
community: "Community 280"
location: "L1"
tags:
  - graphify/document
  - graphify/EXTRACTED
  - community/Community_280
---

# reports/STEP4.md

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

File [docs/reports/STEP4.md](vscode://file/C:/Users/3agamawy/fieldgeom/docs/reports/STEP4.md) · 60 lines

Recent commits:

- 2026-12-07 · `5a634ac3d` · docs: step 5 stage 1 measured, and what the GPU work is for (U25 to U29)
- 2026-12-07 · `297306b25` · docs: step 4, the GPU speed check, measured

### Full text

#### Step 4: the GPU speed check

2026-12-07. Pass marks: `specs/STEP4.md`. Both compilers pass 378 of 378 tests.

| # | Mark | Result |
|---|---|---|
| 40 | Correct | pass: 0 wrong in 2,000,000 checked points of five large public parts. The card and the processor gave the same bits at all 160 million points |
| 41 | Precise | pass: the largest stated error is 0.00065 mm. The largest difference from the reference was 0.00005 mm |
| 42 | Speed, everything counted | scattered points 1.9x to 3.6x, slices 1.7x to 27.8x, against all 12 threads |

On scattered points four of the five parts are below the 3x line of mark 42.

##### The numbers

Million points a second, GTX 1080 against i7-8700K (12 threads), 16 million points a run. Each
cell: scattered / slices.

| Part (faces) | Reference | Bricks on the CPU | Card only | With transfers | With everything | Card against CPU, everything counted |
|---|---|---|---|---|---|---|
| `nist_ctc_04_asme1_rd` (517) | 0.165 / 0.175 | 27.3 / 40.8 | 97.8 / 577.8 | 69.9 / 171.6 | 61.6 / 129.4 | 2.4x / 3.4x |
| `nist_ctc_02_asme1_rc` (663) | 0.098 / 0.100 | 14.9 / 25.7 | 59.6 / 479.0 | 48.0 / 162.0 | 18.9 / 22.0 | 1.9x / 1.7x |
| `t5hard_sprocket_U_a_orig` (2,924) | 0.198 / 0.201 | 25.1 / 38.7 | 91.8 / 567.8 | 66.8 / 170.0 | 66.4 / 167.2 | 2.7x / 4.3x |
| `t3med_double_simplex_sprocket_gt` (1,626) | 0.105 / 0.106 | 30.6 / 49.8 | 114.7 / 832.7 | 78.1 / 188.4 | 77.5 / 185.0 | 2.5x / 3.7x |
| `grooved_shaft` (753) | 0.051 / 0.050 | 4.46 / 5.02 | 17.3 / 330.4 | 16.2 / 141.0 | 16.2 / 139.4 | 3.6x / 27.8x |

"Bricks on the CPU" is without the points that go back. The last column counts them on both sides.

The build times below are those of step 4. Step 5 replaced the builder (`STEP5.md`).

| Part | Build | Memory | Back to the reference | Largest stated error | Gaps in the file |
|---|---|---|---|---|---|
| `nist_ctc_04_asme1_rd` | 9.9 s | 334 MB | 0.009% / 0.012% | 6.5e-4 mm | 2.9e-4 mm |
| `nist_ctc_02_asme1_rc` | 20.5 s | 1,254 MB | 0.30% / 0.38% | 5.3e-4 mm | 7.7e-2 mm |
| `t5hard_sprocket_U_a_orig` | 8.2 s | 232 MB | 0 / 0 | 2.0e-4 mm | 6.1e-5 mm |
| `t3med_double_simplex_sprocket_gt` | 7.0 s | 216 MB | 0 / 0 | 2.3e-4 mm | 2.6e-3 mm |
| `grooved_shaft` | 63.0 s | 2,582 MB | 0 / 0 | 2.5e-4 mm | 7.4e-12 mm |

##### What it tells us

- **Most of the gain is the bricks, not the card.** On the same processor they answer 87 to 470
  times as many points a second as the reference, at a wider but stated error.
- **The card itself is fast, and moving the data is not.** Alone it is 3.6x to 4.0x the processor
  on scattered points and 14x to 66x on slices. On slices the transfers take most of the time:
  24 bytes go up for each point and 28 come back.
- **A few hard points cost a lot.** On `nist_ctc_02_asme1_rc` 0.3% of the points go back, and they
  take more than half of the time. Nearly all of them lie beside spline and ellipse edges, which
  give a distance in the bricks but do not tell the side.

##### Limits

- 34 faces of `nist_ctc_02_asme1_rc` are not evaluated yet (P5), and 9% of its points are unknown.
- Memory and build time are high on two parts, and the bricks are built on the processor.
- The processor code is not hand-vectorised. If it were, the card's lead would shrink.
- The constants of the error bound were derived by hand and are checked by tests, not proven by a
  tool.
- Near the axis of a cylinder, cone or torus points still go back. On small parts that share can
  be large: 24.5% on the fixture `wedge`.
- One card, of 2016. Nothing here says what a newer one does.

How it is built: `DECISIONS.md`, G1 to G9.
<!-- context:end -->

## Connections
- [[README]] - `references` [EXTRACTED]
- [[ROADMAP]] - `references` [EXTRACTED]
- [[Step 4 the GPU speed check_1]] - `contains` [EXTRACTED]

#graphify/document #graphify/EXTRACTED #community/Community_280
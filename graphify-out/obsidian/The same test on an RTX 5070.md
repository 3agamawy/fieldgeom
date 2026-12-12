---
source_file: "docs/reports/FORMULA.md"
type: "document"
community: "Community 407"
location: "L117"
tags:
  - graphify/document
  - graphify/EXTRACTED
  - community/Community_407
---

# The same test on an RTX 5070

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[FORMULA_17|docs/reports/FORMULA.md]] › The formula of a design on the GPU
> **The same test on an RTX 5070**
>
> You ran `speedtest` on another computer on 2026-12-07, twice: RTX 5070, Ryzen 7 9800X3D slowed to
> about 1.1 times the i7-8700K. This is the way with bricks, before the formula.
>
> | Job | GTX 1080 | RTX 5070 |
> |---|---|---|
> | Simulated toolpaths a second | 12,353 | 48,215 and 49,032 |
> | 1,000,000 distances | 61.8 ms | 34.5 and 34.0 ms |
> | Make the picture | 740 ms | 552 and 552 ms |
> | Get a designed part ready | 80 ms | 76 and 75 ms |
>
> 0 wrong answers. Getting ready is processor work, so a better GPU does not help it. The formula does.
> The time of the simulations includes the processor looking over all tool places and copying them to
> the GPU, so the GPU itself may be more than 4 times as fast.
>
> **Both methods, 2026-12-08**
>
> You ran the test again on that computer on 2026-12-08, now with both methods: "old" is bricks, "new"
> is the formula. The processor was slowed to 1.07 times the i7-8700K. The result as it came is in
> `docs/reports/speedtest/`.
>
> The programs of the test were built on 2026-12-07. Their formula is the one from before "The last 1%"
> above, which on the GTX 1080 did 3,599 toolpaths a second on `milled_part` where today's does 10,141.
> Today's formula is not measured on the RTX 5070.
>
> | Job | GTX 1080 old | GTX 1080 new | RTX 5070 old | RTX 5070 new |
> |---|---|---|---|---|
> | Simulated toolpaths a second, GPU only | 15,500 | 14,615 | 72,949 | 68,152 |
> | The same, whole job with the processor's part | 12,908 | 12,294 | 53,482 | 50,262 |
> | New versions of a design a second, one toolpath each | 8.6 | 4,108 | 9.9 | 8,352 |
> | Get a design ready | 85.0 ms | 0.7 ms | 76.0 ms | 0.7 ms |
> | Get a design ready and 10,000 distances, all exact | 85.9 ms | 55.2 ms | 76.8 ms | 55.2 ms |
> | The same by the formula alone, about 99% exact | | 1.7 ms | | 1.5 ms |
> | 1,000,000 distances | 61.7 ms | 71.9 ms | 35.2 ms | 42.2 ms |
> | Make the picture | 747 ms | 474 ms | 597 ms | 387 ms |
>
> Simulated toolpaths a second, GPU only, design by design:
>
> | Design | GTX 1080 old | GTX 1080 new | RTX 5070 old | RTX 5070 new |
> |---|---|---|---|---|
> | `03-box-through-hole` | 17,793 | 41,715 | 78,698 | 145,707 |
> | `10-rect-pattern-holes` | 16,709 | 13,985 | 74,089 | 63,196 |
> | `11-circular-pattern-flange` | 17,417 | 16,179 | 73,465 | 73,573 |
> | `13-combine-join` | 13,709 | 39,241 | 69,412 | 124,253 |
> | `18-hole-features` | 17,569 | 10,383 | 82,701 | 48,343 |
> | `40-box-sphere-torus` | 14,516 | 29,638 | 70,745 | 110,678 |
> | `block_with_hole` | 20,661 | 37,371 | 87,262 | 139,499 |
> | `demo_block` | 17,759 | 26,555 | 78,976 | 107,891 |
> | `milled_part` | 9,645 | 3,599 | 53,203 | 20,613 |
> | `rounded_pocket` | 15,494 | 34,310 | 72,915 | 129,309 |
>
> - **Simulations, GPU only: the RTX 5070 is 4.7 times as fast** with either method (4.71 and 4.66).
>   Design by design it is 4.2 to 5.5 times with the old method and 3.2 to 5.7 times with the new one.
>   For the whole job it is 4.1 times.
> - **Old against new comes out the same on both GPUs:** the new method is 0.94 times as fast on the
>   GTX 1080 and 0.93 times on the RTX 5070, over the ten designs.
> - **The answers are the same.** 0 wrong on both. The new method could not tell at 22,985 of
>   10,240,000 tool places (0.22%), the same number on every design on both GPUs.
> - **With the old method the RTX 5070 waited half the time.** In the GPU-only part its driver saw it
>
> *… 6 more lines in the source.*

Open in VS Code: [docs/reports/FORMULA.md:117](vscode://file/C:/Users/3agamawy/fieldgeom/docs/reports/FORMULA.md:117)
<!-- context:end -->

## Connections
- [[Both methods, 2026-12-08]] - `contains` [EXTRACTED]
- [[The formula of a design on the GPU]] - `contains` [EXTRACTED]

#graphify/document #graphify/EXTRACTED #community/Community_407
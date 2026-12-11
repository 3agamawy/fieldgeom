---
source_file: "docs/reports/STEP5.md"
type: "document"
community: "Community 353"
location: "L202"
tags:
  - graphify/document
  - graphify/EXTRACTED
  - community/Community_353
---

# Where the time goes

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[STEP5|docs/reports/STEP5.md]] › Step 5: the engine on the GPU › Review of all three stages
> **Where the time goes**
>
> All measured in stages 2 and 3. What each points to was not tried.
>
> | Measured | It points to |
> |---|---|
> | A command with 100,000 points takes 0.6 to 1.2 s on top of loading. One point alone takes 0.2 to 0.6 s: the GPU is started and the part prepared. The other 0.4 to 0.7 s goes into 100,000 lines of text, read and written. The GPU's own answering is 60 to 170 million points a second, copies counted | An engine that stays loaded, asked without text in between, and simulations that can be called (B15 …
> | Bricks on the processor: 17 to 28 million points a second on the 8 processors that tests may use. The reference: 0.07 to 0.15 | Bricks on the processor where there is no GPU (B16) |
> | On slices the GPU alone does 330 to 570 million points a second, and 140 to 170 with the copies to and from it | Memory that the GPU reads directly, 8 bytes back in place of 32 where only the distance is wanted, grid points made on the GPU |
> | On points anywhere the GPU alone does 78 to 100 million a second, a quarter to a seventh of its speed on slices | Sorting the points by place before they are sent |
> | Of 1.8 s for a shaded surface the GPU takes 0.04 s. The rest is one thread of our own code | The surface code on several threads |
> | Simulations: the kernel for several solids ran one solid a fifth slower than the kernel for one, also with its turn skipped. Float64 code in the first run cost another fifth, although hardly a point used it | What a kernel carries costs more than what it computes. Timing the GPU's work apart, then a profiler: memory, registers or float64 |
> | 325 MB for the 544,188 cells of `nist_ctc_04_asme1_rd`: about 620 bytes a cell, of which the cell itself is 40 | Lists shared between neighbouring cells |

Open in VS Code: [docs/reports/STEP5.md:202](vscode://file/C:/Users/3agamawy/fieldgeom/docs/reports/STEP5.md:202)
<!-- context:end -->

## Connections
- [[Review of all three stages]] - `contains` [EXTRACTED]

#graphify/document #graphify/EXTRACTED #community/Community_353
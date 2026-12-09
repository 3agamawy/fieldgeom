---
source_file: "docs/plans/VIEWER_FIXES.md"
type: "document"
community: "Community 197"
location: "L69"
tags:
  - graphify/document
  - graphify/EXTRACTED
  - community/Community_197
---

# The items

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[plansVIEWER_FIXES|docs/plans/VIEWER_FIXES.md]] › Plan: the eleven fixes from the test of the web viewer
> **The items**
>
> **1. A box far too large around a part with slightly sloped walls**
>
> **Wrong:** a solid whose faces include cones with a very small half-angle
> gets a bounding box that reaches to the cones' tips, metres away. The drawing tolerance, which is
> set from the box, then comes out more than ten times too coarse.
> **Where:** `src/brep/face_set_build.cpp`, the rule for cone tips near lines 895 to 920, and
> `stretch_box` in `src/brep/kernel.cpp`.
> **Do:** the box of a face comes from the trimmed face (its edges and, for a curved face, the
> extreme points inside its loops), never from the untrimmed surface. A cone's tip counts only when
> it lies inside the face's loops.
> **Test first:** a shape-file or generated solid with a truncated cone of 1 degree half-angle whose
> tip is 2 m away. Mark: the box is within 1e-9 mm plus the solid's stated slack of the true box of
> the solid. Mark: no existing `Kernel.*`, `Bricks.*`, `Boundary.*` test changes its result, and the
> answers on that solid are bit for bit as before (the box is only a bound).
>
> **2. "Outline after" shows the time since the page opened**
>
> **Where:** `apps/web/src/workspace.tsx` line 385 and where `times.outline` is set.
> **Do:** time from the start of that file's load to its outline; the same for the solid's time.
> **Test:** a unit test in `apps/web/test` for the timing function, and in `browser.mjs`: open a
> second file 5 s after the first; its label must show under 5 s.
>
> **Checkpoint: full suites, both compilers.**
>
> **3 (A). The page says what the GPU did**
>
> **Wrong:** nothing on the page says whether the GPU was used, why not, or how much was left to the
> processor. The service already carries this (`gpu_json` in `apps/service/service.cpp`,
> `api::GpuUse`, the reason in `src/api/gpu_evaluator.cpp` line 166).
> **Do:** for the solid and for each cut, show one line: "GPU: 98.7% of the points, processor: 1.3%"
> or "Processor only: <the reason>". Add the share to `GpuUse` if it is not there.
> **Marks:** started with `--no-gpu` the page says "Processor only" with the reason; with the GPU on
> a test model it shows a share, and the two shares add up to 100%. Both in `browser.mjs`.
>
> **4 (B). A part never loses the whole GPU for lack of memory**
>
> **Wrong:** when a part's tables do not fit in the GPU's memory, the whole part is answered by the
> processor (about 2,600 points a second was measured), so its solid takes many minutes.
> **Where:** `src/api/gpu_evaluator.cpp` (the `bad_alloc` path), `src/gpu/brick_engine.cu`,
> `src/brep/bricks_build.cpp`.
> **Do:** build and upload the bricks in pieces that fit: ask the GPU how much memory is free, keep a
> margin, split the part's bricks into groups of space, and answer group by group. What still does
> not fit goes to the processor, group by group, not the whole part. Bits must not depend on the
> grouping.
> **Test first:** a setting that pretends the GPU has little memory (for example
> `FG_GPU_MEMORY_MB`, test use only). Marks: with the limit at a quarter of what a test part needs,
> the answers are bit for bit those without a limit; the GPU still answers at least 90% of the
> points; `GpuUse` says how many groups were used.
>
> **5 (E). An error bound for each place, not one for the whole part**
>
> **Wrong:** a STEP solid states one bound for every answer: twice its largest gap anywhere
> (`d.slack = 2.0 * d.info.tolerance + ...` in `src/brep/face_set_build.cpp` near 893 and 920;
> `docs/ARCHITECTURE.md` lines 462 to 468; `docs/specs/P2.md` section 3). One loose seam somewhere
> makes every answer on the part look too coarse to mill by, although exact faces away from that
> seam were measured right to 3.3e-10 mm.
> **Do, in this order:**
> 1. Size it first: read how `slack` reaches an answer on the processor, in the bricks and on the
>
> *… 94 more lines in the source.*

Open in VS Code: [docs/plans/VIEWER_FIXES.md:69](vscode://file/C:/Users/3agamawy/fieldgeom/docs/plans/VIEWER_FIXES.md:69)
<!-- context:end -->

## Connections
- [[1. A box far too large around a part with slightly sloped walls]] - `contains` [EXTRACTED]
- [[10 (F). The numbers of a picked face]] - `contains` [EXTRACTED]
- [[11. Sharing on the local network, done properly]] - `contains` [EXTRACTED]
- [[2. Outline after shows the time since the page opened]] - `contains` [EXTRACTED]
- [[3 (A). The page says what the GPU did]] - `contains` [EXTRACTED]
- [[4 (B). A part never loses the whole GPU for lack of memory]] - `contains` [EXTRACTED]
- [[5 (E). An error bound for each place, not one for the whole part]] - `contains` [EXTRACTED]
- [[6. The fingerprint covers freeform faces]] - `contains` [EXTRACTED]
- [[7. Tabs keep their view, and finished solids survive a reload]] - `contains` [EXTRACTED]
- [[8 (C). Drawing measure it, a picture early, more cores, an honest bar]] - `contains` [EXTRACTED]
- [[9 (D). The points the GPU leaves to the processor]] - `contains` [EXTRACTED]
- [[Plan the eleven fixes from the test of the web viewer]] - `contains` [EXTRACTED]

#graphify/document #graphify/EXTRACTED #community/Community_197
---
source_file: "docs/OPEN_QUESTIONS.md"
type: "concept"
community: "Community 2"
location: "L211"
tags:
  - graphify/concept
  - graphify/EXTRACTED
  - community/Community_2
---

# D3: the review of libfive and nTop is still owed before M7

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[docsOPEN_QUESTIONS|docs/OPEN_QUESTIONS.md]] › Open questions › A. Affecting Phase 1 results now
> - **Item 2, freeform points left to the processor: stopped without a fix.** On the public parts the
>   mark holds (at most 2% of the points). Your own part still misses it, and it takes minutes for the
>   solid; the figures are in `samples/P6_PRIVATE.md` only. What was tried: the cell limit is not what
>   holds it back (the bricks came out identical without it), and the processor already spreads its
>   points over all its threads. Not yet tried: answering more of those points on the GPU (the main
>   reasons are "side" and "trim"), and a nearest-piece search that starts from the GPU's answer.
> - **Item 3, large parts on the GPU: half done.** Building takes about half the GPU memory it took
>   (buffers now grow where they are, `DECISIONS.md` G53). Still open: building the bricks a part of
>   space at a time from the start, with finer cells where lists are long, and the run of your two
>   large parts under the 10 GB cap with nothing else heavy running. One of them gets onto the GPU
>   now; the other still asks for more than the limit. **Question for you:** build a part of space at a
>   time (a bigger change, but it scales to any size), or first try again with everything else closed?
> - **Found on 2026-12-10, the drawing works on flat faces it does not need to.** The drawing lays the
>   same fine grid over every face and then checks each triangle against the field; it never looks at
>   the kind of face. Measured on four public parts drawn on the processor (`bench/face_work.cpp`):
>   flat faces take 40 to 79% of the points asked and 45 to 82% of the triangles. A flat face needs
>   far fewer triangles than that (my estimate, not measured). Faces that lie against another part are
>   not drawn and cost about 2% of the points, so hiding them is not the issue. With the GPU the
>   waste is small in seconds; on the processor it is most of the time. A fix would use coarse cells
>   inside a flat face and the fine grid only at its edges. The catch: away from the edges that part of
>   the picture would trust the face's own formula, where now every triangle is checked against the
>   field.
> - **Found the same day, one solid can keep a whole assembly off the GPU.** A solid marked as passing
>   through itself (`face_set.crossing`) is not given to the GPU, and then the whole file is answered by
>   the processor. The same mark was a false alarm on a part in step 3 (fixed in `0f3edd92c`), so it is
>   worth checking whether a mark on a large assembly is real. It is a measurement to make first, not
>   a fix.
> - **My recommendation:** check the crossing marks first, since a false one costs the most, then do
>   the flat-face saving, then item 3's part-by-part build. Item 2 needs a decision on how much more
>   to spend, since it did not give way to the cheap ideas.

Open in VS Code: [docs/OPEN_QUESTIONS.md:211](vscode://file/C:/Users/3agamawy/fieldgeom/docs/OPEN_QUESTIONS.md:211)
<!-- context:end -->

## Connections
- [[M7 CAD modeling layer]] - `references` [EXTRACTED]
- [[docsOPEN_QUESTIONS]] - `references` [EXTRACTED]
- [[libfive and nTop no certified distance bound and no persistent identity found (weak evidence)]] - `references` [INFERRED]

#graphify/concept #graphify/EXTRACTED #community/Community_2
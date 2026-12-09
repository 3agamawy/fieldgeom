---
source_file: "docs/specs/FREEFORM_GPU.md"
type: "document"
community: "Community 351"
location: "L82"
tags:
  - graphify/document
  - graphify/EXTRACTED
  - community/Community_351
---

# The search in the engine

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[FREEFORM_GPU|docs/specs/FREEFORM_GPU.md]] › Freeform faces on the GPU
> **The search in the engine**
>
> A piece of a freeform face becomes one more kind of entry in the list of a brick, beside planes,
> cylinders and edges. The GPU then gives the whole answer (distance, nearest face, side) near a
> freeform face as it does near any other. What cannot be proven for a piece stays a box that says
> "ask the processor". Solids whose surface passes through itself stay on the processor until part 3.
>
> How finely a face is cut. A piece is cut until it is within 0.00005 mm of the face and its second
> derivatives change little over it. Where the parameters of a face run unevenly, as on many blends,
> the second rule alone can ask for thousands of pieces on a face of a few millimetres. So a face gets
> about as many pieces as its share of the solid: at most the larger of 1,024 and 200,000 times the
> square of its size over the size of the solid. A face that wants more is cut again with a looser
> limit on its second derivatives, up to four times, the last time with none. A point near a piece
> whose second derivatives change more is found by searching, or else left to the processor: never a
> wrong answer, only a slower one. `Patch.ASmallFaceGetsFewPiecesHoweverItsParameterRuns` holds it.
>
> The same public parts as in the trial, and the solids of `tests/patch_test.cpp` that are written
> once with exact and once with freeform surfaces. Points all around the part and within 1 mm of its
> faces.
>
> | Mark | What is measured | Pass |
> |---|---|---|
> | F1 | Every answer the GPU certifies holds the processor's, side included | no exception |
> | F2 | The stated error of an answer | below 0.001 mm, as for every other face |
> | F3 | The processor's bricks and the GPU's | the same bits |
> | F4 | Points left to the processor, the part in the middle | at most 2% |
> | F5 | Whole answers a second, GPU with the points left to the processor, against 8 threads: the part in the middle | at least 10 times |
> | F6 | Parts without a freeform face | at most 5% slower than today |
> | F7 | Building the bricks on the GPU, the part in the middle | at most 5 s |

Open in VS Code: [docs/specs/FREEFORM_GPU.md:82](vscode://file/C:/Users/3agamawy/fieldgeom/docs/specs/FREEFORM_GPU.md:82)
<!-- context:end -->

## Connections
- [[Freeform faces on the GPU]] - `contains` [EXTRACTED]

#graphify/document #graphify/EXTRACTED #community/Community_351
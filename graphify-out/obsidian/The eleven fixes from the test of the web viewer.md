---
source_file: "docs/reports/VIEWER_FIXES.md"
type: "document"
community: "Community 348"
location: "L1"
tags:
  - graphify/document
  - graphify/EXTRACTED
  - community/Community_348
---

# The eleven fixes from the test of the web viewer

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[reportsVIEWER_FIXES|docs/reports/VIEWER_FIXES.md]]
> **The eleven fixes from the test of the web viewer**
>
> Plan: `docs/plans/VIEWER_FIXES.md`. Run unattended on the night of 2026-12-08 to 2026-12-09.
>
> - **Done:** all eleven items, each with its test, committed on this computer; nothing pushed.
> - **Checkpoints, full suites:** after item 2, 470 of 470 with both compilers. After item 5 (run
>   before its commit): MSVC 476 of 477, the one failure an `fg view` test that expected the old
>   processor line, fixed in its own commit and passed alone, the full MSVC run not repeated then;
>   clang-cl 477 of 477. After item 11: MSVC 488 of 488, clang-cl 488 of 488.
> - **Not met:** on one of the owner's parts, drawn without the card, the bar still stands still up
>   to 7.7 s inside one step (mark: 5 s). The public parts meet it.
> - **Not verified:** F6 of `specs/FREEFORM_GPU.md` (needs an old build); item 1's "bit for bit" after
>   the change to where an apex is decided (section below); `--listen` from a second computer through
>   the firewall rule; another of the owner's parts (does not fit under the memory cap, 3 GB tonight).
> - **Questions:** (1) one of the owner's parts: the card refuses it ("a solid is not closed, or has
>   a face without a box") and the processor is slow: look into its model? Answered on 2026-12-09: a
>   wrong side at a fold within the file's gaps was taken for a self-crossing, fixed in 0f3edd92c.
>   (2) More memory for the night runs, so that large parts and the loose-corner box (over 3 GB) can
>   be drawn? The cap is 10 GB since 2026-12-09. (3) The test assembly leaves 7.9% of its points outside its bricks: should the bricks
>   cover more (item 9 section)? (4) Build the old version once to measure F6?
>
> **The table after each item**
>
> Public parts: `tests/data/step/milled_part.stp` (exact faces only) and
> `samples/benchcad/edit-bench/steps/t2med_torsion_spring_gt.step` (freeform faces). Measured through
> the service as the page uses it (open the file, ask for the solid), one file at a time under
> `tools/gentle.ps1`, GTX 1080. "Time to the solid" runs from sending the file to the finished
> drawing. The GPU's share is of the points the drawing asked; the rest went to the processor. The
> owner's own files were measured too; their rows stay on this computer.
>
> | Item | What was measured, before → after | Exact part: time to the solid, GPU, processor | Freeform part: time to the solid, GPU, processor |
> |---|---|---|---|
> | Start | | 1.90 s, 100%, 0% | 3.20 s, 99.888%, 0.112% |
> | 1 | Box of the six frustum test solids beyond the true box: up to 31.5 mm → at most 7.5e-13 mm (mark 1e-9 mm plus the slack). One of the owner's parts: its drawing tolerance became about 12 times finer. Freeform part's box 20.020 x 41.070 x 19.800 → 20.020 x 40.393 x 19.800 mm | 1.85 s, 100%, 0% | 3.11 s, 99.902%, 0.098% |
> | 2 | "Outline after" of a tab that comes back, in the browser test (outline first shown after 0.03 s, tab left for 5 s): 5.2 s → 0.03 s. A file opened 5 s after another: 0.03 s before and 0.04 s after (that part was right already) | page only, engine as after item 1 | page only, engine as after item 1 |
> | 3 | What the page says about the GPU, in the browser test: nothing → "Solid — GPU: 100% of the points, processor: 0%" and the same line for a cut (bracket); started with `--no-gpu`: nothing → "Processor only: the engine was started without the graphics card", for the solid and the cut. Before, a job without the GPU gave no reason at all; exact answers now say "exact answers were asked for, which …
> | 4 | `bracket.stp`, 20,000 points, with the card limited to a quarter of what its bricks take (2,836,480 of 11,345,920 bytes): before, the whole part went to the processor; after, 64 groups, the card answered 20,000 of 20,000 points, 0 answers differ from those without a limit. Parts of the cube against the whole on the processor, 7 test parts: 139,999 of 140,000 points with the same bits, 1 left …
> | 5 | Widest bound away from a loose seam. Box with one edge curve moved 0.003 mm, 8,116 points on the tight faces: 0.006 → 1.3e-12 mm; beside the seam never below 0.006 mm (E1, E2). Box with a corner 0.01 mm off (`box_displaced_vertex.stp`), near the opposite corner: processor 0.0192 → 6.7e-13 mm, card 0.0200 → 4.3e-5 mm (its float32 bound alone); near the loose corner both ≥ 0.02 mm. Cut of 1,60 …
> | 6 | Fingerprint of a part with freeform faces: `FG1-PART-` and INCOMPLETE (the rule before) → a full `FG1-` code. Test parts with a B-spline surface or a surface of revolution or extrusion (3 files): 60 moves, the same code; 10 control points moved by 0.001 mm, none missed; read back, 3,000 points inside both stated bounds. First 10 public freeform parts (BenchCAD): 200 moves, the same code; 256 …
> | 7 | In the browser test: the bracket left with a cut (z at 0.3, nearest face, outside too) and looked at along x, then the box shown and the bracket again. Before: the camera went back to the corner view and the cut was off (the page kept nothing per tab; the new check failed at its first step). After: camera position, target, up and zoom within 1e-9 of what they were, the cut, what it shows and …
> | 8 | Bar, pictures, processors. With the card: the bar stood still up to 0.68 s and went 10% a round → it moves by the points answered in each round, named ("round N: step, n of m points"), stood still at most 0.59 s, never went back. First picture: none before the end → 1.38 s (exact) and 1.80 s (freeform) after the request; on screen in the browser the freeform part shows its first picture 3.02 …
> | 9 | Points left to the processor, by reason: not counted → counted (section below). Public freeform drawing: 832 of 848,343, 823 "no side" and 9 "a box is near"; the processor took 0.122 s for them. The largest reason is not one the plan fixes on the GPU, and the points already go to the processor in one batch per question over the 8 allowed threads. F1 to F5 and F7 of `specs/FREEFORM_GPU.md` pa …
> | 10 | What a click says about a face: its entity and kind → its numbers in the model's frame (new request `GET models/:id/face?patch=N`, shown under "The face" in the panel). On the generated test models, against `tools/gen_step_fixtures.py`: cylinder radius 7.5 and diameter 15 mm, axis through (5, -3, 2) along (0, 0, 1), both circles 7.5 mm, the seam 22 mm, 2 plane neighbours; frustum end radii  …
> | 11 | Sharing on the network: a separate bridge program → `--listen ADDRESS`. Unit tests with 127.0.0.2 standing for the network address: with the key 200 (key, cookie, start link 303); without the key, with another Host (3 kinds) or from another Origin (3 kinds) 403; nothing answers at 127.0.0.1 on that port. Without the option: the link still names 127.0.0.1, Host 127.0.0.2 is refused, nothing  …
>
> **Why `tests/data/determinism/field.txt` changed (items 1 and 5)**
>
> The plan asks for answers to stay bit for bit the same. The determinism file is not a list of
> answers: it is a digest of the face set's identity, of samples at 1,500 points drawn from the solid's
> box plus 20%, and of closest points. So it changes when the box or the identity changes, even where
> every answer at a fixed point is the same.
>
> - Item 1 made the faces' boxes tight. The solid's box shrank, so the 1,500 points moved, and the
>   face set's identity holds the boxes. Answers at fixed points, old code against new, 2,000 points
>   on each of the six frustum test solids: identical on the three upright ones; on the two tilted
>   ones and the one up to its apex, the middles, the gradient, the face and the side identical, the
>   ends of the stated bound moved by at most 3.98e-13 mm (the rounding allowance follows the reach,
>   which comes from the boxes). The change to where an apex is decided came after this comparison,
>   and the comparison was not repeated: "bit for bit" is only partly checked for item 1.
> - Item 5 made the bound local on purpose (decision G50): the identity now holds each face's gap,
>
> *… 78 more lines in the source.*

Open in VS Code: [docs/reports/VIEWER_FIXES.md:1](vscode://file/C:/Users/3agamawy/fieldgeom/docs/reports/VIEWER_FIXES.md:1)
<!-- context:end -->

## Connections
- [[After the eleven the sizes of a design under a click (2026-12-11)]] - `contains` [EXTRACTED]
- [[Item 9 why points go to the processor]] - `contains` [EXTRACTED]
- [[The table after each item]] - `contains` [EXTRACTED]
- [[Where a drawing's time goes (item 8)]] - `contains` [EXTRACTED]
- [[Why `testsdatadeterminismfield.txt` changed (items 1 and 5)]] - `contains` [EXTRACTED]
- [[reportsVIEWER_FIXES]] - `contains` [EXTRACTED]

#graphify/document #graphify/EXTRACTED #community/Community_348
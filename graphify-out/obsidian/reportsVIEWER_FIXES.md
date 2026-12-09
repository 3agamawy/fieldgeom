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

# reports/VIEWER_FIXES.md

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

File [docs/reports/VIEWER_FIXES.md](vscode://file/C:/Users/3agamawy/fieldgeom/docs/reports/VIEWER_FIXES.md) · 71 lines

Recent commits:

- 2026-12-09 · `91d270851` · Service: share on the local network with --listen (item 11)
- 2026-12-09 · `70abaecd8` · Viewer: a picked face gives the numbers of the file (item 10)
- 2026-12-09 · `05d848b8b` · Count the points the card leaves to the processor by reason
- 2026-12-09 · `f29172108` · Drawing: time each step, an honest bar, a picture on the way
- 2026-12-09 · `4a9ede1cf` · Tabs keep their view, and finished solids survive a reload (viewer fixes, item 7)
- 2026-12-09 · `53427179d` · The fingerprint covers freeform faces (viewer fixes, item 6)
- 2026-12-09 · `4d1b40515` · Bound each answer by the gaps of the faces near it (viewer fixes, item 5)
- 2026-12-09 · `a59d23999` · Take the bricks to the GPU a part of space at a time
- 2026-12-09 · `03a66193a` · Say on the page what the GPU did, and why not
- 2026-12-09 · `d390b05ae` · Count a file's times from its own load, once
- and 1 earlier

### Full text

#### The eleven fixes from the test of the web viewer

Plan: `docs/plans/VIEWER_FIXES.md`. Run unattended on the night of 2026-12-08 to 2026-12-09.
(Summary to come at the end of the run.)

##### The table after each item

Public parts: `tests/data/step/milled_part.stp` (exact faces only) and
`samples/benchcad/edit-bench/steps/t2med_torsion_spring_gt.step` (freeform faces). Measured through
the service as the page uses it (open the file, ask for the solid), one file at a time under
`tools/gentle.ps1`, GTX 1080. "Time to the solid" runs from sending the file to the finished
drawing. The GPU's share is of the points the drawing asked; the rest went to the processor. The
owner's own files were measured too; their rows stay on this computer.

| Item | What was measured, before → after | Exact part: time to the solid, GPU, processor | Freeform part: time to the solid, GPU, processor |
|---|---|---|---|
| Start | | 1.90 s, 100%, 0% | 3.20 s, 99.888%, 0.112% |
| 1 | Box of the six frustum test solids beyond the true box: up to 31.5 mm → at most 7.5e-13 mm (mark 1e-9 mm plus the slack). One of the owner's parts: its drawing tolerance became about 12 times finer. Freeform part's box 20.020 x 41.070 x 19.800 → 20.020 x 40.393 x 19.800 mm | 1.85 s, 100%, 0% | 3.11 s, 99.902%, 0.098% |
| 2 | "Outline after" of a tab that comes back, in the browser test (outline first shown after 0.03 s, tab left for 5 s): 5.2 s → 0.03 s. A file opened 5 s after another: 0.03 s before and 0.04 s after (that part was right already) | page only, engine as after item 1 | page only, engine as after item 1 |
| 3 | What the page says about the GPU, in the browser test: nothing → "Solid — GPU: 100% of the points, processor: 0%" and the same line for a cut (bracket); started with `--no-gpu`: nothing → "Processor only: the engine was started without the graphics card", for the solid and the cut. Before, a job without the GPU gave no reason at all; exact answers now say "exact answers were asked for, which only the processor gives" | engine answers as after item 1 (only the reasons are new) | engine answers as after item 1 |
| 4 | `bracket.stp`, 20,000 points, with the card limited to a quarter of what its bricks take (2,836,480 of 11,345,920 bytes): before, the whole part went to the processor; after, 64 groups, the card answered 20,000 of 20,000 points, 0 answers differ from those without a limit. Parts of the cube against the whole on the processor, 7 test parts: 139,999 of 140,000 points with the same bits, 1 left to the whole | 1.89 s, 100%, 0% | 3.10 s, 99.902%, 0.098% |
| 5 | Widest bound away from a loose seam. Box with one edge curve moved 0.003 mm, 8,116 points on the tight faces: 0.006 → 1.3e-12 mm; beside the seam never below 0.006 mm (E1, E2). Box with a corner 0.01 mm off (`box_displaced_vertex.stp`), near the opposite corner: processor 0.0192 → 6.7e-13 mm, card 0.0200 → 4.3e-5 mm (its float32 bound alone); near the loose corner both ≥ 0.02 mm. Cut of 1,600 points without the card: exact part median 2.5e-12 → 1.3e-12 mm; freeform part (one seam of 3.5e-6 mm) below 1e-6 mm 0 → 84 points; loose-corner box 0 → 513. 100 public files (E3): 0 answers outside their bound of 18,600 (processor) and 15,603 (bricks), 2,770 bounds narrower, by up to 4.1e-7 mm | 2.07 s, 100%, 0% | 3.03 s, 99.902%, 0.098% |
| 6 | Fingerprint of a part with freeform faces: `FG1-PART-` and INCOMPLETE (the rule before) → a full `FG1-` code. Test parts with a B-spline surface or a surface of revolution or extrusion (3 files): 60 moves, the same code; 10 control points moved by 0.001 mm, none missed; read back, 3,000 points inside both stated bounds. First 10 public freeform parts (BenchCAD): 200 moves, the same code; 256 control points moved 0.001 mm, none missed; 10,000 points inside both stated bounds (+0.000001 mm, the text's precision), largest difference of the middles 0.000342 mm. The freeform table part: `FG1-07cac30d-…`, `--check` 4.3e-7 mm. The four old marks still pass; the code of the cylinder with a slanted cut in `FINGERPRINT.md` (2026-12-07) is unchanged | not drawn again: the drawing is unchanged by this item | not drawn again: the drawing is unchanged by this item |
| 7 | In the browser test: the bracket left with a cut (z at 0.3, nearest face, outside too) and looked at along x, then the box shown and the bracket again. Before: the camera went back to the corner view and the cut was off (the page kept nothing per tab; the new check failed at its first step). After: camera position, target, up and zoom within 1e-9 of what they were, the cut, what it shows and the colours the same. Reload: before, the page had the service forget every finished job, so a reload drew the solid again; after, the finished solids stay with the service while their files are open, and after the reload the solid is on screen with no new drawing job | page only, engine as after item 5 | page only, engine as after item 5 |
| 8 | Bar, pictures, processors. With the card: the bar stood still up to 0.68 s and went 10% a round → it moves by the points answered in each round, named ("round N: step, n of m points"), stood still at most 0.59 s, never went back. First picture: none before the end → 1.38 s (exact) and 1.80 s (freeform) after the request; on screen in the browser the freeform part shows its first picture 3.02 s after its load starts (mark 5 s), solid at 3.86 s. Same triangles: digests of points and triangles equal before and after, on the card and without it. Without the card (8 processors allowed): exact 6.352 → 5.518 s, freeform 70.22 → 63.902 s, the bar stood still 35.66 s (text) and 44.06 s (number) → 0.71 s, first picture of the freeform part at 38.2 s. Not met: a private part drawn without the card still stands still up to 7.7 s inside one step (rows in the private notes) | 2.199 s → 1.968 s (other run 1.918 s), 100%, 0% | 3.202 s → 3.135 s (other runs 3.181 s, 3.217 s), 99.902%, 0.098% |
| 9 | Points left to the processor, by reason: not counted → counted (section below). Public freeform drawing: 832 of 848,343, 823 "no side" and 9 "a box is near"; the processor took 0.122 s for them. The largest reason is not one the plan fixes on the GPU, and the points already go to the processor in one batch per question over the 8 allowed threads. F1 to F5 and F7 of `specs/FREEFORM_GPU.md` pass on the 11 trial families; F6 not measured | 2.170 s, 100%, 0% (counting only; the drawing is unchanged) | 3.201 s, 99.902%, 0.098% |
| 10 | What a click says about a face: its entity and kind → its numbers in the model's frame (new request `GET models/:id/face?patch=N`, shown under "The face" in the panel). On the generated test models, against `tools/gen_step_fixtures.py`: cylinder radius 7.5 and diameter 15 mm, axis through (5, -3, 2) along (0, 0, 1), both circles 7.5 mm, the seam 22 mm, 2 plane neighbours; frustum end radii 6 and 11 mm; torus radii 20 and 6 mm; sphere 12.5 mm about (1, 2, 3); the box's top through z = 12.7 facing (0, 0, 1), 4 edges, 4 neighbours: all bit for bit. The cone's half angle (atan(5/15)) and the circles' length (15 pi) agree within 4 units in the last place, the apex (0, 0, -18) within 1e-12 mm. In the browser a click on the cylinder shows "Cylinder, radius 7.5 mm, diameter 15 mm" | page and service only, drawing unchanged | page and service only, drawing unchanged |
| 11 | Sharing on the network: a separate bridge program → `--listen ADDRESS`. Unit tests with 127.0.0.2 standing for the network address: with the key 200 (key, cookie, start link 303); without the key, with another Host (3 kinds) or from another Origin (3 kinds) 403; nothing answers at 127.0.0.1 on that port. Without the option: the link still names 127.0.0.1, Host 127.0.0.2 is refused, nothing answers at 127.0.0.2, mark 46 passes as before. 0.0.0.0, ::, [::] and IPv6 addresses are refused, by the program with a reason. The program printed the link and the line "Everyone with the link sees every open file."; `start_viewer.bat --listen 0.0.0.0` reached the program. Not tried: a second computer and the firewall rule (needs an administrator) | service only, drawing unchanged | service only, drawing unchanged |

##### Where a drawing's time goes (item 8)

Seconds, final build, one run each, through the service under `tools/gentle.ps1` (8 processors).
Each step's time holds the time it waited for the field's answers; "field" is the sum of those
waits. "Write" is turning the cells into the result, and pictures on the way.

| Part, evaluator | Rounds | Grow | Crossings | Corners | Triangles | Check | Write | Field | Time to the solid |
|---|---|---|---|---|---|---|---|---|---|
| Exact, card | 6 | 0.062 | 0.640 | 0.303 | 0.125 | 0.437 | 0.105 | 0.146 | 1.968 |
| Freeform, card | 5 | 0.073 | 0.625 | 0.357 | 0.173 | 0.396 | 0.269 | 0.251 | 3.135 |
| Exact, processor | 6 | 0.758 | 1.503 | 0.615 | 0.244 | 1.963 | 0.231 | 3.646 | 5.518 |
| Freeform, processor | 5 | 9.109 | 15.227 | 8.603 | 8.117 | 21.714 | 0.461 | 61.419 | 63.902 |

With the card, no step is large: the field's answers take 7 to 8% of the time. The steps add up to
1.67 s of the exact part's 1.968 s and 1.89 s of the freeform part's 3.135 s; the rest is reading
the file, building the bricks and fetching the result. Without the card the field's
answers take 96% of the freeform part's time. So the only change to the work itself was to
share the processor's points over the threads a few at a time (before, each thread took one
stretch and the others waited for the slowest). A picture is sent after a round once 1 s has gone
by since the start (then every 3 s), so that a part drawn in under a second is not slowed by it.

##### Item 9: why points go to the processor

Before, the service said how many points the card left to the processor, not why. Now each is
counted under one reason (`GpuUse::left_by`, `left_by` and `asking` in the service's answer): the
bricks' own seven (outside their cube, no list, nothing answers, a face that is not evaluated is
near, a box float32 cannot answer is near, a trim cannot be told, no side), and "unknown",
"answered with a bound wider than allowed", "exact answers asked for" and "the card failed or its
part of space did not go there". Drawings of the public parts, final build, card:

| Part | Points asked | Left to the processor | Why | Processor's time for them |
|---|---|---|---|---|
| Exact | 563,079 | 0 | | 0 s |
| Freeform | 848,343 | 832 (0.098%) | no side 823, a box is near 9 | 0.122 s of the field's 0.234 s |

The largest reason is "no side", which is neither of the two the plan names for a fix on the GPU
(a freeform piece not proven, near a seam). So the rule "otherwise batch them and answer them on
all allowed processors" applies, and it holds already: each question of the drawing sends all its
left points to the processor at once, over the 8 allowed threads, shared a few at a time since
item 8. On the 11 trial families (`docs/specs/FREEFORM_GPU.md`, result of 2026-12-09) the largest
reasons are "a box is near" and, on the twisted drill, "a trim cannot be told"; marks F1 to F5 and
F7 pass there, F6 was not measured.
<!-- context:end -->

## Connections
- [[The eleven fixes from the test of the web viewer]] - `contains` [EXTRACTED]

#graphify/document #graphify/EXTRACTED #community/Community_348
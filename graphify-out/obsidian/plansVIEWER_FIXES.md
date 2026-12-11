---
source_file: "docs/plans/VIEWER_FIXES.md"
type: "document"
community: "Community 287"
location: "L1"
tags:
  - graphify/document
  - graphify/EXTRACTED
  - community/Community_287
---

# plans/VIEWER_FIXES.md

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

File [docs/plans/VIEWER_FIXES.md](vscode://file/C:/Users/3agamawy/fieldgeom/docs/plans/VIEWER_FIXES.md) · 228 lines

Recent commits:

- 2026-12-09 · `234ede7d3` · Box faces by their trimmed edges, decide the cone apex once

### Full text

#### Plan: the eleven fixes from the test of the web viewer

Written 2026-12-08 for an unattended overnight run. The owner tested the viewer (P4) on real files
and found the items below. Do them in this order, one at a time. Each item has what is wrong, where
to look, what to do, and how to prove it.

The private notes that go with this plan are in `samples/VIEWER_FIXES_PRIVATE.md` (never committed).
They name the owner's own files that showed each problem. Nothing about those files goes into the
repository, a commit message, a test name or any service: no names, sizes, shapes or counts.

##### Rules for the run

Read `CLAUDE.md` and `docs/PROJECT_BRIEF.md` first. On top of them:

1. **The computer cannot take a full load.** Every build, test and program goes through
   `tools/gentle.ps1`, one at a time. Never two runs at once. No `grooved_shaft` runs.
2. **Before starting, free the memory.** A viewer service (`fg_service.exe`) and a Python bridge on
   port 8765 may still be running from the evening. End both (`Get-Process fg_service`, and the
   `python` process whose command line holds `share_bridge.py`). About 8 GB free is needed for a
   full test suite. If `gentle` says under 1 GB is allowed, stop and write that in the report.
3. **Commit locally, never push.** Small commits, one concern each, message ending with the
   `Co-Authored-By` line of the model doing the work. After each commit run
   `pwsh -NoProfile -File tools/gentle.ps1 pwsh -NoProfile -File graphify-out/refresh.ps1` and
   commit the result as "graphify: refresh after <sha>". Do not update graph notes by hand.
4. **Tests before the change.** Write the failing test first, see it fail, then fix.
5. **Never state a number that was not measured.** No silent failure: what cannot be done on the
   GPU or cannot be proven must be said on the page and in the answer.
6. **Do not change a pass mark to make it pass.** If a mark below cannot be met, stop that item,
   write what was measured, and go on with the next item that does not depend on it.
7. **Install nothing.** Node.js is in `D:\node-v26.14.0`, CUDA in `D:\cuda-12.6.2`.
8. **Engine-made test parts are fields** (shape files), not STEP. STEP only for supplied files.
   Public STEP files for tests are in `samples/benchcad` and `tests/data/step`.
9. **Stop after item 11.** Do not start P6 or anything else.

###### Commands

```powershell
# whole build and tests (long; only at the three checkpoints below)
pwsh tools/gentle.ps1 pwsh -NoProfile -File tools/build.ps1
pwsh tools/gentle.ps1 pwsh -NoProfile -File tools/build.ps1 -Preset clang-cl

# a group of tests of the default build (never a colon in the filter; one group per run)
pwsh tools/gentle.ps1 build/default/tests/fg_tests.exe --gtest_filter="Bricks.*"

# the page
$env:Path = "D:\node-v26.14.0;" + $env:Path; $env:npm_config_cache = "D:/npm-cache"
cd apps/web; npm test; npm run build; cd ../..

# the viewer in a real browser, without a window (pictures go to out/web)
$env:FG_GENTLE_PROCESSORS = 8
pwsh tools/gentle.ps1 D:/node-v26.14.0/node.exe apps/web/test/browser.mjs build/default/apps/fg_service.exe "C:/Program Files (x86)/Microsoft/Edge/Application/msedge.exe" out/web
```

To build one target only, load the compiler environment as `tools/build.ps1` does and run
`cmake --build build/default --target <name>` under `gentle` with `CMAKE_BUILD_PARALLEL_LEVEL=2`.
`gentle` does not pass on the child's error output: send it to a file. `.cu` files are not covered
by the format check. Format with the clang-format of the Visual Studio Build Tools.

**Checkpoints for the full suites with both compilers:** after item 2, after item 5, after item 11.
Between them run only the test groups an item touches, the page tests and the browser test.

###### The table after each item

Add one row per item to `docs/reports/VIEWER_FIXES.md` (create it): the item, what was measured
before and after, and on one public freeform part and one public exact part: time to the solid,
share of points answered by the GPU, share left to the processor. Private parts are measured too,
but their rows go only into `samples/VIEWER_FIXES_PRIVATE.md`.

##### The items

###### 1. A box far too large around a part with slightly sloped walls

**Wrong:** a solid whose faces include cones with a very small half-angle
gets a bounding box that reaches to the cones' tips, metres away. The drawing tolerance, which is
set from the box, then comes out more than ten times too coarse.
**Where:** `src/brep/face_set_build.cpp`, the rule for cone tips near lines 895 to 920, and
`stretch_box` in `src/brep/kernel.cpp`.
**Do:** the box of a face comes from the trimmed face (its edges and, for a curved face, the
extreme points inside its loops), never from the untrimmed surface. A cone's tip counts only when
it lies inside the face's loops.
**Test first:** a shape-file or generated solid with a truncated cone of 1 degree half-angle whose
tip is 2 m away. Mark: the box is within 1e-9 mm plus the solid's stated slack of the true box of
the solid. Mark: no existing `Kernel.*`, `Bricks.*`, `Boundary.*` test changes its result, and the
answers on that solid are bit for bit as before (the box is only a bound).

###### 2. "Outline after" shows the time since the page opened

**Where:** `apps/web/src/workspace.tsx` line 385 and where `times.outline` is set.
**Do:** time from the start of that file's load to its outline; the same for the solid's time.
**Test:** a unit test in `apps/web/test` for the timing function, and in `browser.mjs`: open a
second file 5 s after the first; its label must show under 5 s.

**Checkpoint: full suites, both compilers.**

###### 3 (A). The page says what the GPU did

**Wrong:** nothing on the page says whether the GPU was used, why not, or how much was left to the
processor. The service already carries this (`gpu_json` in `apps/service/service.cpp`,
`api::GpuUse`, the reason in `src/api/gpu_evaluator.cpp` line 166).
**Do:** for the solid and for each cut, show one line: "GPU: 98.7% of the points, processor: 1.3%"
or "Processor only: <the reason>". Add the share to `GpuUse` if it is not there.
**Marks:** started with `--no-gpu` the page says "Processor only" with the reason; with the GPU on
a test model it shows a share, and the two shares add up to 100%. Both in `browser.mjs`.

###### 4 (B). A part never loses the whole GPU for lack of memory

**Wrong:** when a part's tables do not fit in the GPU's memory, the whole part is answered by the
processor (about 2,600 points a second was measured), so its solid takes many minutes.
**Where:** `src/api/gpu_evaluator.cpp` (the `bad_alloc` path), `src/gpu/brick_engine.cu`,
`src/brep/bricks_build.cpp`.
**Do:** build and upload the bricks in pieces that fit: ask the GPU how much memory is free, keep a
margin, split the part's bricks into groups of space, and answer group by group. What still does
not fit goes to the processor, group by group, not the whole part. Bits must not depend on the
grouping.
**Test first:** a setting that pretends the GPU has little memory (for example
`FG_GPU_MEMORY_MB`, test use only). Marks: with the limit at a quarter of what a test part needs,
the answers are bit for bit those without a limit; the GPU still answers at least 90% of the
points; `GpuUse` says how many groups were used.

###### 5 (E). An error bound for each place, not one for the whole part

**Wrong:** a STEP solid states one bound for every answer: twice its largest gap anywhere
(`d.slack = 2.0 * d.info.tolerance + ...` in `src/brep/face_set_build.cpp` near 893 and 920;
`docs/ARCHITECTURE.md` lines 462 to 468; `docs/specs/P2.md` section 3). One loose seam somewhere
makes every answer on the part look too coarse to mill by, although exact faces away from that
seam were measured right to 3.3e-10 mm.
**Do, in this order:**
1. Size it first: read how `slack` reaches an answer on the processor, in the bricks and on the
   GPU, and write half a page into `docs/specs/P2.md` before touching code. If it needs a change
   to the brick format that costs more than a day, stop here and report.
2. Keep the gap of each edge and each corner (the reader measures them already) instead of only the
   largest. An answer's bound is rounding plus twice the largest gap among the edges and corners of
   the faces that could be the nearest at that place, never less than the gap of the nearest
   face's own edges. The part-wide value stays available as "worst on this part".
3. The viewer lists the loosest seams of the file: the faces, the edge, the gap.
**Marks (proposed to the owner on 2026-12-08; the overnight start counts as agreed):**
- E1: on an exact face away from any seam with a gap, the stated bound is under 0.000001 mm.
- E2: next to a loose seam the bound is never smaller than that seam's gap. The existing test that
  shifts a file by a known amount must still pass.
- E3: no answer lies outside its stated bound, against an independent reference, on the test
  parts and on 100 public parts, on the processor and on the GPU.
- E4: the page lists the loosest seams with their faces and gaps.
- E5: processor and GPU bricks stay bit for bit the same.
Report differences at the same number of decimals on both sides, with a difference column.

**Checkpoint: full suites, both compilers.**

###### 6. The fingerprint covers freeform faces

**Wrong:** a part with a freeform face gets `FG1-PART-` and `INCOMPLETE`
(`docs/reports/FINGERPRINT.md`, mark 4).
**Do:** write B-spline surfaces and curves, and surfaces of revolution and extrusion, into the
equation in the part's own frame (degrees, knots, weights, control points), and into the code.
**Marks (proposed, same rule as E):** a part with freeform faces gets a full `FG1-` code; moved or
turned it keeps it (20 moves each of 10 public freeform parts); one control point moved by
0.001 mm changes it; the written equation read back gives the engine's distances within the stated
bound at 1,000 points a part. The four old marks still pass. Codes of the private parts stay local.

###### 7. Tabs keep their view, and finished solids survive a reload

**Wrong:** switching tabs resets the camera and the cut of the tab that comes back; reloading the
page starts the solid of the shown file again although the service has it.
**Where:** `apps/web/src/workspace.tsx` (`drawings`, `drawingOf`), the surface request in
`apps/service/service.cpp` near line 599.
**Do:** keep camera, cut and colouring per file in the page; the service keeps a finished solid
for as long as the file is open, and the page asks for it before it asks for a new drawing.
**Marks, in `browser.mjs`:** after a tab change and back, camera and cut are the same; after a
reload a finished solid is on screen without a new drawing job (count the jobs).

###### 8 (C). Drawing: measure it, a picture early, more cores, an honest bar

**Wrong:** the bar moves 10% a round whatever the work (`src/mesh/surface.cpp` lines 254 to 283:
`kRounds = 10`, `job_.report("drawing the surface", round / kRounds)`), nothing is shown until the
end, and only 3 to 4 cores were busy.
**Do, in this order:**
1. Time each step of a drawing (growing, checking triangles, field answers, packing) and write
   the table. Tune only what the table shows as large.
2. Send the first picture after the first round and replace it as rounds finish.
3. Progress is points answered over points expected in this round, with the round named.
4. Use the allowed processors for the points that go to the processor.
**Marks:** the first picture of a public freeform part is on screen within 5 s; the bar never
stands still for more than 5 s while work goes on and never goes backwards; the finished solid is
the same triangles as before the change; the time to the finished solid is not longer than before.

###### 9 (D). The points the GPU leaves to the processor

**Wrong:** about 1.3% of the points of a drawing go back to the processor and take most of the
time.
**Do:** after item 8's table, count them by reason (freeform piece not proven, near a seam, solid
that passes through itself, table too large). Fix the largest reason on the GPU if it is one of
the first two; otherwise batch them and answer them on all allowed processors. This item also
measures marks F1 to F7 of `docs/specs/FREEFORM_GPU.md` and writes them into that file.
**Marks:** F1 to F7 as written there. Where one fails, report the number and do not loosen it.

###### 10 (F). The numbers of a picked face

**Wrong:** a click names the face and its kind only. The page receives `[entity id, kind]` per
face.
**Do:** a request `face` in the service that gives, in the model's frame and millimetres: plane
(point, normal), cylinder (axis, radius, diameter), cone (axis, apex, half-angle, radii at its two
ends), sphere, torus (both radii), freeform (kind, degrees, counts); its edges with kind and
length or radius; its neighbour faces. Show it in the panel when a face is picked. Read only: no
editing, and no naming of chamfers or rounds (that is later work, with the design-for-milling
checks).
**Marks:** on the generated test models the numbers equal the generator's, at full precision; a
unit test for the request, and a pick in `browser.mjs` that shows a radius.

###### 11. Sharing on the local network, done properly

**Wrong:** the service listens on `127.0.0.1` only (`service.cpp` lines 319 and 707), so sharing
needed a separate bridge program.
**Do:** an option `--listen <address>` (default as today). With it the service binds that address,
accepts that address as Host and Origin, still demands the key, prints the link to send, and says
in one line that everyone with the link sees every open file. `start_viewer.bat` passes the
option through. `docs/RUNBOOK.md` gets the steps, with the firewall rule an administrator must
add. Never bind `0.0.0.0` without the option.
**Marks:** without the option everything is as today (mark 46 of `docs/specs/P4.md`); with it a
request to the address with the key is answered, and one without the key, with another Host or
from another Origin is refused. Unit tests for each.

**Checkpoint: full suites, both compilers. Then stop.**

##### What to leave for the owner in the morning

`docs/reports/VIEWER_FIXES.md`: at most 15 lines on top (what is done, what failed and why, the
questions), then the table. Update `docs/TASKS.md`, and `docs/DECISIONS.md` for items 4, 5 and
11. Update `docs/RUNBOOK.md` and `docs/specs/P4.md` where the page changed. Do not touch
`README.md`. Nothing is pushed.
<!-- context:end -->

## Connections
- [[Plan the eleven fixes from the test of the web viewer]] - `contains` [EXTRACTED]

#graphify/document #graphify/EXTRACTED #community/Community_287
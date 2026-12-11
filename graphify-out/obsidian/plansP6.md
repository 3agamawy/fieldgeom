---
source_file: "docs/plans/P6.md"
type: "document"
community: "Community 274"
location: "L1"
tags:
  - graphify/document
  - graphify/EXTRACTED
  - community/Community_274
---

# plans/P6.md

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

File [docs/plans/P6.md](vscode://file/C:/Users/3agamawy/fieldgeom/docs/plans/P6.md) · 131 lines

Recent commits:

- 2026-12-09 · `cfa28bdc1` · docs: the plan for P6, hardening on real files

### Full text

#### Plan: P6, hardening on real files

Written 2026-12-09 for unattended runs. Brief section on P6: run on all samples, report which
entity kinds appear and which are unsupported, and performance on larger assemblies (thousands of
faces). Added from the owner's tests of the viewer on 2026-12-08 and 2026-12-09: memory, freeform
points left to the processor, and the overlap check on every solid (A7).

The private notes for this plan are in `samples/P6_PRIVATE.md` (never committed). They name the
owner's files behind each item and hold their measurements.

##### Rules for the run

Read `CLAUDE.md`, `docs/PROJECT_BRIEF.md` and `docs/reports/VIEWER_FIXES.md` first. Then:

1. **The computer cannot take a full load.** Every build, test and program goes through
   `tools/gentle.ps1`, one at a time, never two at once. No `grooved_shaft`. The cap is 10 GB, never
   more than free memory less 3 GB. If `gentle` allows under 1 GB, wait and try again; if it stays
   so, write that in the report and stop.
2. **Before starting, end any running `fg_service.exe`**, so its memory is free.
3. **Commit locally, never push.** Small commits, one concern each, message ending with the
   `Co-Authored-By` line of the model doing the work. After each commit run
   `pwsh -NoProfile -File tools/gentle.ps1 pwsh -NoProfile -File graphify-out/refresh.ps1` and commit
   it as "graphify: refresh after <sha>" (send git's output to a file: it prints a lot).
4. **Tests before the change.** Write the test, see it fail, then fix. If a test cannot fail first,
   say so in the commit.
5. **Never state a number that was not measured. No silent failure.**
6. **Do not loosen a pass mark.** If one cannot be met, stop that item, write what was measured, and
   go on with the next item that does not depend on it.
7. **Install nothing. No OpenCascade or other B-rep kernel in the engine.** Do not touch `README.md`.
8. **The owner's STEP files are secret** (`samples/step/`, and the uploads named in the private
   notes). Nothing measured on them goes into any committed file, commit message, test name or graph
   note: no names, numbers, sizes, angles, face or edge ids, counts, codes, and no sentence such as
   "a private part with ...". Their rows go only into `samples/P6_PRIVATE.md`. Never print a test
   log of those files; read only pass or fail and the numbers needed. Before the last commit, search
   every commit since the start of the run for the numbers in `samples/P6_PRIVATE.md`.
9. **Stop after item 8.** Do not start Phase 2 or anything else.

Commands, test filters and the browser test are as in `docs/plans/VIEWER_FIXES.md`, "Commands".
Full suites with both compilers: after item 3, after item 6, and after item 8.

##### The items

###### 1. The viewer shares its memory fairly, and says how much it has

**Wrong:** the service gets one memory limit when it starts and every open file shares it, so one
large file pushes the others off the GPU, and the page does not say why.
**Do:** the service learns its limit (from `gentle`'s job object if there is one, else from free
memory) and keeps a budget per file: a file whose GPU tables do not fit in what is left is told so
before it is built, and smaller files keep theirs. Closing a file gives its memory back. The page
shows "memory: used of allowed" and, for a file left to the processor for memory, how much it would
need.
**Marks:** with a limit set for the test, opening a large and then a small test part leaves the
small one on the GPU; closing a file returns its memory (measured); the page shows the numbers; in
the browser test.

###### 2. Freeform points left to the processor

**Wrong:** on one of the owner's parts, more than 2% of the drawing's points were left to the
processor and took nearly all of the time (numbers in the private notes). Mark F4 of
`docs/specs/FREEFORM_GPU.md` allows 2%.
**Do:** first count the points left by reason (`GpuUse::left_by`, item 9 of the viewer fixes) on
that part and on the 11 public freeform parts of the trial. Fix the largest reason on the GPU when
it can be proven there; otherwise make the processor's part faster (batches over all allowed
threads, the search started from the GPU's nearest piece). Never a wrong answer to gain speed.
**Marks:** at most 2% left on the owner's part and on the middle public part; F1 to F3 still hold;
the time to the solid of the owner's part at most a fifth of what it was; table of reasons before and
after.

###### 3. Large parts reach the GPU

**Wrong:** the bricks of a large part are built whole on the processor before they are split (item
4 of the viewer fixes), so the peak needs more than 5 GB; the lists of a cell grow long when the
tree stops at its cell limit; a buffer grows by half again and holds old and new at once.
**Do:** build the bricks part of space by part from the start, each part within the memory left;
let the tree go finer where lists are long; grow buffers by what is needed. Bits must not depend on
how the parts are cut (as now).
**Marks:** both of the owner's large parts (private notes) get onto the GPU under the 10 GB cap
with nothing else heavy running, and the peak is written down; processor and GPU bits as before on
the test parts (`Bricks.*`); no test part slower to build by more than 10%.

**Checkpoint: full suites, both compilers.**

###### 4. The overlap check on every solid (A7), with the old way kept

**Decided by the owner on 2026-12-09:** check every solid for a surface that passes through
itself, not only solids with freeform faces; keep the current way (freeform solids only) available
in case it is too slow, to find the balance by measuring.
**Do:** an engine option, `overlap_check = all | freeform` (default `all`), on the engine
configuration, `fg` (`--overlap-check`) and the service (`--overlap-check`). Make the search cheap
enough for exact solids.
**Marks:** the generated self-touching and overlapping test solids are found with `all`; load time
over the public files with `all` against `freeform`, as a table (median and worst); no solid of the
1,588 public files found crossing that is not (check each one found by hand or against the ray
count); the owner's parts: no false crossing.

###### 5. One run over all sample files with today's engine

**Do:** load every public sample file (NIST, STEPcode, SolidCraft, BenchCAD and the others in
`samples/`, not the owner's) through one loaded engine, with `--overlap-check all`. Report, as the
brief asks: entity kinds that appear and which are not converted, files that fail and why, and
against the earlier reports (`P2.md`, `FREEFORM.md`): sign disagreements with the ray count (was 0),
answers outside their bound (was 0 on 100 files), certified share per folder. Anything worse than
before is a defect to fix or to explain.
**Marks:** 0 sign disagreements; 0 answers outside their bound; every file that fails has a reason
in the report; the report in `docs/reports/P6.md`.

###### 6. Larger assemblies

**Do:** find public assemblies of thousands of faces among the samples (or build one from public
parts with a shape file of placements). Measure: load, outline, solid, a cut, 10,000 probes, memory,
GPU share. Fix what the measurements show as large.
**Marks:** an assembly of at least 5,000 faces: outline within 2 s, a cut within 2 s, the solid
within 30 s on this computer, probes the same bits as the parts alone; if a mark is not met, the
table says where the time goes.

**Checkpoint: full suites, both compilers.**

###### 7. Loose ends from the viewer fixes

- F6 of `docs/specs/FREEFORM_GPU.md`: build the commit before the freeform pieces (`2e9e35cc4`) in a
  separate build folder and compare parts without freeform faces (mark: at most 5% slower).
- The test assembly that leaves 7.9% of its points outside its bricks: cover them, or explain.
- The bar that stood still 7.7 s inside one step: mark 5 s.
- `docs/reports/P4.md`: the viewer's pass marks 43 to 52 with what was measured; the owner's own
  check is still to come and is marked so.

###### 8. Report and documents

`docs/reports/P6.md`: at most 15 lines on top (done, failed and why, questions), then a table per
item. Update `docs/TASKS.md`, `docs/DECISIONS.md` (items 1, 3, 4), `docs/RUNBOOK.md` and
`docs/ARCHITECTURE.md` where they change. Nothing is pushed. Stop: GATE 1 is the owner's review.
<!-- context:end -->

## Connections
- [[Plan P6, hardening on real files]] - `contains` [EXTRACTED]
- [[ROADMAP]] - `references` [EXTRACTED]

#graphify/document #graphify/EXTRACTED #community/Community_274
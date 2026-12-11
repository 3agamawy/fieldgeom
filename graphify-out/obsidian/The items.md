---
source_file: "docs/plans/P6.md"
type: "document"
community: "Community 274"
location: "L41"
tags:
  - graphify/document
  - graphify/EXTRACTED
  - community/Community_274
---

# The items

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[plansP6|docs/plans/P6.md]] › Plan: P6, hardening on real files
> **The items**
>
> **1. The viewer shares its memory fairly, and says how much it has**
>
> **Wrong:** the service gets one memory limit when it starts and every open file shares it, so one
> large file pushes the others off the GPU, and the page does not say why.
> **Do:** the service learns its limit (from `gentle`'s job object if there is one, else from free
> memory) and keeps a budget per file: a file whose GPU tables do not fit in what is left is told so
> before it is built, and smaller files keep theirs. Closing a file gives its memory back. The page
> shows "memory: used of allowed" and, for a file left to the processor for memory, how much it would
> need.
> **Marks:** with a limit set for the test, opening a large and then a small test part leaves the
> small one on the GPU; closing a file returns its memory (measured); the page shows the numbers; in
> the browser test.
>
> **2. Freeform points left to the processor**
>
> **Wrong:** on one of the owner's parts, more than 2% of the drawing's points were left to the
> processor and took nearly all of the time (numbers in the private notes). Mark F4 of
> `docs/specs/FREEFORM_GPU.md` allows 2%.
> **Do:** first count the points left by reason (`GpuUse::left_by`, item 9 of the viewer fixes) on
> that part and on the 11 public freeform parts of the trial. Fix the largest reason on the GPU when
> it can be proven there; otherwise make the processor's part faster (batches over all allowed
> threads, the search started from the GPU's nearest piece). Never a wrong answer to gain speed.
> **Marks:** at most 2% left on the owner's part and on the middle public part; F1 to F3 still hold;
> the time to the solid of the owner's part at most a fifth of what it was; table of reasons before and
> after.
>
> **3. Large parts reach the GPU**
>
> **Wrong:** the bricks of a large part are built whole on the processor before they are split (item
> 4 of the viewer fixes), so the peak needs more than 5 GB; the lists of a cell grow long when the
> tree stops at its cell limit; a buffer grows by half again and holds old and new at once.
> **Do:** build the bricks part of space by part from the start, each part within the memory left;
> let the tree go finer where lists are long; grow buffers by what is needed. Bits must not depend on
> how the parts are cut (as now).
> **Marks:** both of the owner's large parts (private notes) get onto the GPU under the 10 GB cap
> with nothing else heavy running, and the peak is written down; processor and GPU bits as before on
> the test parts (`Bricks.*`); no test part slower to build by more than 10%.
>
> **Checkpoint: full suites, both compilers.**
>
> **4. The overlap check on every solid (A7), with the old way kept**
>
> **Decided by the owner on 2026-12-09:** check every solid for a surface that passes through
> itself, not only solids with freeform faces; keep the current way (freeform solids only) available
> in case it is too slow, to find the balance by measuring.
> **Do:** an engine option, `overlap_check = all | freeform` (default `all`), on the engine
> configuration, `fg` (`--overlap-check`) and the service (`--overlap-check`). Make the search cheap
> enough for exact solids.
> **Marks:** the generated self-touching and overlapping test solids are found with `all`; load time
> over the public files with `all` against `freeform`, as a table (median and worst); no solid of the
> 1,588 public files found crossing that is not (check each one found by hand or against the ray
> count); the owner's parts: no false crossing.
>
> **5. One run over all sample files with today's engine**
>
> **Do:** load every public sample file (NIST, STEPcode, SolidCraft, BenchCAD and the others in
> `samples/`, not the owner's) through one loaded engine, with `--overlap-check all`. Report, as the
> brief asks: entity kinds that appear and which are not converted, files that fail and why, and
>
> *… 31 more lines in the source.*

Open in VS Code: [docs/plans/P6.md:41](vscode://file/C:/Users/3agamawy/fieldgeom/docs/plans/P6.md:41)
<!-- context:end -->

## Connections
- [[1. The viewer shares its memory fairly, and says how much it has]] - `contains` [EXTRACTED]
- [[2. Freeform points left to the processor]] - `contains` [EXTRACTED]
- [[3. Large parts reach the GPU]] - `contains` [EXTRACTED]
- [[4. The overlap check on every solid (A7), with the old way kept]] - `contains` [EXTRACTED]
- [[5. One run over all sample files with today's engine]] - `contains` [EXTRACTED]
- [[6. Larger assemblies]] - `contains` [EXTRACTED]
- [[7. Loose ends from the viewer fixes]] - `contains` [EXTRACTED]
- [[8. Report and documents]] - `contains` [EXTRACTED]
- [[Plan P6, hardening on real files]] - `contains` [EXTRACTED]

#graphify/document #graphify/EXTRACTED #community/Community_274
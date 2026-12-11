---
source_file: "docs/reports/P6.md"
type: "document"
community: "Community 275"
location: "L1"
tags:
  - graphify/document
  - graphify/EXTRACTED
  - community/Community_275
---

# P6 report: hardening on real files

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[reportsP6|docs/reports/P6.md]]
> **P6 report: hardening on real files**
>
> Plan: `docs/plans/P6.md`. Run unattended on 2026-12-09 and 2026-12-10; nothing pushed.
>
> - **Done:** items 1, 4, 5, 6 and 7, but for one mark of item 6: a probe inside a part of an assembly
>   is as right as the part alone gives it, but not always the same bits.
> - **Partly:** item 3. Building takes half the GPU memory it took. Building a part of space at a time
>   was not done.
> - **Stopped:** item 2. The public part meets the mark: 0.0526% of its points are left, 2% allowed.
> - **Full suites:** after item 3, MSVC 493 of 493 and clang-cl 492 of 493 (a test that could fail by
>   chance, since put right). After item 6, 504 of 504 with both. Only documents changed after that.
> - **Not verified:** item 3 under the 10 GB cap (4 to 6 GB were free to use); an assembly of
>   thousands of faces made by a CAD program (no public one was found, so one was put together from
>   public parts); your own check of the viewer (`P4.md`).
> - **Questions:** (1) item 3: build large parts a part of space at a time, or try with everything
>   else closed first? (2) Should the engine answer touching parts on the GPU (item 7.2)? (3) May the
>   fingerprint's equation of a part that folds onto itself pass through itself by 1e-6 mm?
> - The marks on your own files: `samples/P6_PRIVATE.md`, on this computer only.
>
> **Item 1. The viewer shares its memory, and says how much it has**
>
> | Measured | Before | After |
> |---|---|---|
> | A freeform part (`t2med_twisted_drill_gt`) opened alone, time to the solid | 162.0 s, 26.0% of the points left to the processor | 2.7 s, 0.70% |
> | Browser test, 11 MB allowed: a large test file, then a small one | | the GPU answers 72.4% of the points of the large one and 100% of the small one's; 5 MB taken, then 7.2 MB, and 2.3 MB after the large one was closed |
> | Browser test, too little allowed | no reason | "not enough memory for its bricks, they would need at least 1.5 MB" |
>
> **Item 2. Freeform points left to the processor**
>
> Stopped; what the marks on the public parts ask for holds. Reasons on the public freeform parts, in
> points left while the solid is drawn: helical gear 875 (side), torsion spring 832 (823 side, 9 a box
> is near), bevel gear 658 (262 side, 287 trim, 109 box), cotter pin 1,127 (902 side, 224 box, 1
> trim), worm screw 4,994 (3,009 side, 1,980 trim, 5 box), twisted drill 2,506 (1,875 side, 609 trim,
> 22 box), and rivet, frame, nut and pan head none.
>
> **Item 3. Large parts reach the GPU**
>
> The GPU's memory while building, at most, and the time that building takes, one run each:
>
> | Part | Bricks | Before (`2bbc8dd9c`) | After |
> |---|---|---|---|
> | NIST ctc02 | 1,286 MB | 3,075 MiB, 0.828 s | 1,703 MiB, 0.909 s |
> | Twisted drill | 923 MB | 2,917 MiB, 0.676 s | 1,451 MiB, 0.624 s |
> | Worm screw | 817 MB | 2,412 MiB, 0.970 s | 1,175 MiB, 0.930 s |
> | Bevel gear | 686 MB | 2,360 MiB, 0.991 s | 1,157 MiB, 1.013 s |
> | Helical gear | 301 MB | 1,158 MiB, 0.284 s | 645 MiB, 0.285 s |
>
> **Why ctc02 did not fit in between.** Runs of 2026-12-10 said "no graphics card: out of memory".
> Neither the budget of item 1 (`fg_speed_check` has none) nor the freeform pieces caused it (the
> commit before item 3 builds it). The first try at item 3 did: buffers that grow by an eighth
> instead of a half. Near the end of a large build that holds the old and the new buffer at almost
> full size. It came to more than the 5 GB that `gentle` allowed, which counts the GPU's memory too.
> Now a large buffer grows where it is (decision G53) and the part needs less than before.
>
> **Item 4. The overlap check on every solid**
>
> | 1,595 public files, the middle of 3 runs | `freeform` | `all` |
> |---|---|---|
> | Loading them all | 91.9 s | 107.9 s |
> | One file, median | 2 ms | 9 ms |
>
> *… 77 more lines in the source.*

Open in VS Code: [docs/reports/P6.md:1](vscode://file/C:/Users/3agamawy/fieldgeom/docs/reports/P6.md:1)
<!-- context:end -->

## Connections
- [[Item 1. The viewer shares its memory, and says how much it has]] - `contains` [EXTRACTED]
- [[Item 2. Freeform points left to the processor]] - `contains` [EXTRACTED]
- [[Item 3. Large parts reach the GPU]] - `contains` [EXTRACTED]
- [[Item 4. The overlap check on every solid]] - `contains` [EXTRACTED]
- [[Item 5. Every public file with today's engine]] - `contains` [EXTRACTED]
- [[Item 6. Larger assemblies]] - `contains` [EXTRACTED]
- [[Item 7. Loose ends]] - `contains` [EXTRACTED]
- [[reportsP6]] - `contains` [EXTRACTED]

#graphify/document #graphify/EXTRACTED #community/Community_275
---
source_file: "docs/OPEN_QUESTIONS.md"
type: "concept"
community: "Community 242"
location: "L74"
tags:
  - graphify/concept
  - graphify/EXTRACTED
  - community/Community_242
---

# B1: CUDA Toolkit install, before P3

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[docsOPEN_QUESTIONS|docs/OPEN_QUESTIONS.md]] › Open questions › A. Affecting Phase 1 results now
> - What it would be: a test-only tool that reads the same files with Open CASCADE and compares
>   bounding boxes, volumes, face counts and, in step 2, distances at sample points. It never ships
>   and the product never links it.
> - Yes: errors of mine that look plausible get caught. Estimated at $90 to $155, mostly in step 2.
>   It changes the brief's rule "do not use OpenCascade", so it needs your explicit yes, and it means
>   installing it (LGPL with an exception, used here as a separate test tool only).
> - No: the brief stays as it is. Real files remain checked by eye and by the files you add (A1).
> - Recommendation: yes, for tests only. A reader that only its author has checked is the largest
>   risk left in P1.
> - **Still open, by your choice on 2026-12-05.** To be raised again after the B-spline edge-curve
>   step and before step 3.
> - On 2026-12-06 you said what you want from it: once B-splines are read, install CadQuery (which
>   brings Open CASCADE) and score the engine on the BenchCAD edit set, by working out its overlap
>   measure for the 748 before/after pairs and comparing with the values recorded there. The install
>   still waits for your yes at that point. Files that need B-spline surfaces (P5) stay outside the
>   score until those are read.
> - **Answered and run on 2026-12-06** ("lets run the occt and bench"): CadQuery 2.8.0 is in the
>   project's own environment, used by a test script outside the repo only. Results in
>   `reports/P2.md`, "After part 2d: the outside check". In short: 745 pairs, 26,956,671 points,
>   19 disagreements, each checked by hand against the part's own geometry and each an error of
>   Open CASCADE's; no file failed.

Open in VS Code: [docs/OPEN_QUESTIONS.md:74](vscode://file/C:/Users/3agamawy/fieldgeom/docs/OPEN_QUESTIONS.md:74)
<!-- context:end -->

## Connections
- [[CUDA must be a 12.x release 12.6 Update 1 or 2 fits the installed driver 560.94]] - `references` [EXTRACTED]
- [[P3 GPU evaluation]] - `references` [EXTRACTED]
- [[U10 CUDA is not installed until it is approved when P3 is next (12.x on D or E)]] - `references` [INFERRED]
- [[Waiting on the user GATE S1, A3, A5, real files, CAD systems, CUDA, Node.js]] - `references` [EXTRACTED]
- [[docsOPEN_QUESTIONS]] - `references` [EXTRACTED]

#graphify/concept #graphify/EXTRACTED #community/Community_242
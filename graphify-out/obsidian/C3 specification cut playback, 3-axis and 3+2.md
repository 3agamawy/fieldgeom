---
source_file: "docs/specs/C3.md"
type: "document"
community: "Community 84"
location: "L1"
tags:
  - graphify/document
  - graphify/EXTRACTED
  - community/Community_84
---

# C3 specification: cut playback, 3-axis and 3+2

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[C3|docs/specs/C3.md]]
> **C3 specification: cut playback, 3-axis and 3+2**
>
> **Status: proposal for the third milestone of Phase 2. Nothing of it is built.** The owner
> ordered Phase 2 on 2026-12-11 (`DECISIONS.md`, U57). The marks below are a draft: they get their
> numbers when the step starts, and they are the owner's to change. The question that had to be
> answered before C3, what the toolpath format keeps (`OPEN_QUESTIONS.md`, B10), was answered on
> 2026-12-11 (`DECISIONS.md`, U59), with the first G-code to read and the rule for gouges.
>
> **Sign convention: NEGATIVE inside (union = min). Units: millimetres.**
>
> **Goal, in plain language**
>
> Read a program, play it against the stock, and show what it leaves: where material remains,
> where the part was gouged, where a part of the tool that does not cut met material or fixture,
> and which move cut the surface under a click. Every finding says which move and which zone of the
> tool, and whether it is proven or only bounded.
>
> **What exists (Implemented & Measured, milestone 1)**
>
> - Nominal tools as stacks of stages: ball, flat and bull ends, with a shank or a holder as further
>   stages, each stage with its zone.
> - The swept field of straight moves, as an enclosure with both ends.
> - The stock as a starting shape minus the sweeps, with a state after every move. The record of a
>   cut surface names the move and the zone of the tool.
> - Frames from machine zero to a tilted work frame. A cut is programmed in a frame of its own, so a
>   3+2 setup is a frame that is tilted.
> - Limits answered yes, no or "cannot say", only by a value whose bound proves the answer.
>
> Numbers: [[reportsPHASE_2_M1|reports/PHASE_2_M1.md]].
>
> **What is to be built (Planned / Roadmap: modelled, not yet measured)**
>
> 1. **The toolpath format**, controller-neutral, in the module `motion`: moves that keep arcs as
>    arcs and the tool axis as a direction, each with the tool it uses and the frame it is
>    programmed in. What else it keeps is question B10. Process data (feeds, speeds) stays outside
>    the geometry modules (step #6).
> 2. **A reader for G-code**, as an importer plugin: G0 to G3 in absolute coordinates. A word it
>    does not know is refused with its line. Nothing is skipped silently.
> 3. **Arcs.** A sweep method for circular moves, behind the same interface as the method for
>    straight moves.
> 4. **Playback.** The state after any move, asked through the engine's service as a job that
>    reports progress and can be cancelled. On the page: scrubbing along the moves.
> 5. **The deviation map.** At points of the uploaded part's surface: how much stock is left, or
>    how deep the cut went into the part. Each value with its bound and its status.
> 6. **Flags**, in the form of verdict that step #34 defines for designs: yes, no or cannot say,
>    with the value, its bound, the place and the record. A gouge: the stock's surface lies inside
>    the part by more than the tolerance. A
>    collision: a zone that does not cut (shank, holder) meets stock or fixture, or a rapid move
>    passes through material. A flag is raised only where the bound proves it. Where it cannot be
>    proven either way the place is counted as "cannot say".
> 7. **Engagement**, as geometry only: how much of the cutting zone is in material at a move.
> 8. **A click on the surface** gives the move that cut it, and the line of the program.
>
> **Draft pass marks**
>
> | Draft | What is measured | Pass |
> |---|---|---|
> | a | The G-code reader | Small programs written by hand give exactly the moves expected. A word outside G0 to G3 in absolute coordinates is refused with its line and its text. 0 words skipped |
> | b | Arcs | The swept field of an arc holds, in its enclosure, the least of an independent outline distance over many places along the arc |
> | c | States | The stock after move `i` of a program with arcs gives the bits of a stock built from the first `i` moves |
>
> *… 32 more lines in the source.*

Open in VS Code: [docs/specs/C3.md:1](vscode://file/C:/Users/3agamawy/fieldgeom/docs/specs/C3.md:1)
<!-- context:end -->

## Connections
- [[C3]] - `contains` [EXTRACTED]
- [[Draft pass marks]] - `contains` [EXTRACTED]
- [[Goal, in plain language_1]] - `contains` [EXTRACTED]
- [[What exists (Implemented & Measured, milestone 1)_1]] - `contains` [EXTRACTED]
- [[What is to be built (Planned  Roadmap modelled, not yet measured)_1]] - `contains` [EXTRACTED]
- [[What the owner answered, and what is still asked]] - `contains` [EXTRACTED]

#graphify/document #graphify/EXTRACTED #community/Community_84
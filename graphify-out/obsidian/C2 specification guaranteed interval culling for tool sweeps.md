---
source_file: "docs/specs/C2.md"
type: "document"
community: "Community 84"
location: "L1"
tags:
  - graphify/document
  - graphify/EXTRACTED
  - community/Community_84
---

# C2 specification: guaranteed interval culling for tool sweeps

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[C2|docs/specs/C2.md]]
> **C2 specification: guaranteed interval culling for tool sweeps**
>
> **Status: the second milestone of Phase 2, started on 2026-12-11. Nothing of it is measured
> yet.** The owner ordered Phase 2 on 2026-12-11 (`DECISIONS.md`, U57), and accepted the draft
> marks of this file as written the same day, with the four proposals that stood below them
> (`DECISIONS.md`, U59). They are marks 168 to 175 now, numbered on from 167, the last mark of
> milestone 1. What is measured will be in `reports/PHASE_2_M2.md`.
>
> **Sign convention: NEGATIVE inside (union = min). Units: millimetres.**
>
> **Goal, in plain language**
>
> A real program has hundreds of thousands of cutter locations. Asking every move at every point is
> far too slow. Culling leaves out the moves that cannot matter at a point. The promise of C2 is
> that culling **changes no answer**: with it and without it, value, bound, gradient, record and
> status are the same bits. And that no contact between tool and material is ever missed because a
> move was left out.
>
> **What exists (Implemented & Measured, milestone 1)**
>
> - Every move has a box. A move whose box is certainly farther than the best answer so far is not
>   asked. The lower end of every move's answer is never below what its box says, so leaving it out
>   cannot change the result. Shown bit for bit on a cube with 60 moves (mark 156,
>   [[reportsPHASE_2_M1|reports/PHASE_2_M1.md]]).
> - That check still looks at the box of every move, one after the other. It is right, and it does
>   not scale: at 500,000 moves it is 500,000 looks for each point.
> - The layer for limits of memory and time (#33) exists over any evaluator. It is not wired to the
>   GPU.
>
> **What is to be built (Planned / Roadmap: modelled, not yet measured)**
>
> 1. **A spatial index of the moves**, behind the interface for spatial structures. A cell lists the
>    moves whose swept box can reach it, and the first move that may have cut there. A point asks
>    only the moves of its cell and of the cells its answer can reach.
> 2. **The float64 reference first.** With the index, the reference gives the bits of the run that
>    asks every move.
> 3. **The sweep on the GPU**, in float32 in a local frame, with a stated bound. Every GPU answer
>    lies within its stated bound of the reference, and the status is never stronger than the
>    reference's.
> 4. **The limits of #33 wired in.** A workload that does not fit the GPU's memory is tiled, a block
>    of moves or a region at a time, or falls back to the processor, and says so.
> 5. **The workload of the brief**, as a benchmark: at least 500,000 cutter locations, a raster
>    finishing pattern of a ball end over a smooth analytic surface on a block of 100 mm, designed
>    for 16 GB of memory. Time and memory are reported.
>
> **Pass marks**
>
> | Mark | What is measured | Pass |
> |---|---|---|
> | 168 | The same bits with and without culling | On randomised scenes (level, slanted and upright moves, plunges, crossing cuts): value, bound, gradient, record and status are the same bits with the index and with every move asked. 0 differ |
> | 169 | No false cull | On a seeded sample of 10,000 points of the large workload, every move is asked as well. Moves left out that would have changed the answer: 0 |
> | 170 | No missed contact | For seeded placements of a tool against the stock, the answer "touches" or "stays clear by at least this much" is the same with and without culling, and every "stays clear" is proven by its bound. 0 differ |
> | 171 | The workload | At least 500,000 cutter locations over a shallow dome. Reported: the time to build the index, the time for each point, the moves asked for each point, and the most memory taken. It runs within 16 GB |
> | 172 | The GPU against the reference | At seeded points every GPU answer lies within its stated bound of the reference. Answers certified on the GPU where the reference says bound-only: 0 |
> | 173 | The cusp on the GPU | The height of the cusp of C1 from the float32 path: the closed form lies in the enclosure and the half-width is at most 50 nm (the mark held over from C1) |
> | 174 | Limits | Under a forced small limit of memory the workload is tiled and gives the bits of the run that was not tiled. A planted fault is reported and no wrong answer leaves |
> | 175 | Both compilers | The reference gives the same bits from MSVC and from clang-cl |
>
> **What the owner answered on 2026-12-11 (`DECISIONS.md`, U59)**
>
>
> *… 6 more lines in the source.*

Open in VS Code: [docs/specs/C2.md:1](vscode://file/C:/Users/3agamawy/fieldgeom/docs/specs/C2.md:1)
<!-- context:end -->

## Connections
- [[C2]] - `contains` [EXTRACTED]
- [[Goal, in plain language]] - `contains` [EXTRACTED]
- [[Pass marks_1]] - `contains` [EXTRACTED]
- [[What exists (Implemented & Measured, milestone 1)]] - `contains` [EXTRACTED]
- [[What is to be built (Planned  Roadmap modelled, not yet measured)]] - `contains` [EXTRACTED]
- [[What the owner answered on 2026-12-11 (`DECISIONS.md`, U59)]] - `contains` [EXTRACTED]

#graphify/document #graphify/EXTRACTED #community/Community_84
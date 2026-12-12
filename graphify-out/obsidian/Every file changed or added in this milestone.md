---
source_file: "docs/reports/PHASE_2_M1.md"
type: "document"
community: "Community 136"
location: "L234"
tags:
  - graphify/document
  - graphify/INFERRED
  - community/Community_136
---

# Every file changed or added in this milestone

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[reportsPHASE_2_M1|docs/reports/PHASE_2_M1.md]] › Phase 2, milestone 1: C1 and steps #31, #32 and #33: results
> **Every file changed or added in this milestone**
>
> Added, the engine:
>
> - `include/fieldgeom/sweep/profile.h`, `src/sweep/profile.cpp`: the tool as round stages.
> - `include/fieldgeom/sweep/sweep.h`, `src/sweep/sweep.cpp`: straight moves, the method for them,
>   and the swept solid as a field.
> - `include/fieldgeom/process/stock.h`, `src/process/stock.cpp`: the stock and its states (#31).
> - `include/fieldgeom/process/frames.h`, `src/process/frames.cpp`: the frames of a setup (#32).
> - `include/fieldgeom/eval/budget.h`, `src/eval/budget.cpp`: limits of memory and time (#33).
>
> Added, the tests: `tests/cut_support.h`, `tests/sweep_test.cpp` (8 tests),
> `tests/stock_test.cpp` (6), `tests/frames_test.cpp` (5), `tests/budget_test.cpp` (3).
>
> Added, the documents: `docs/specs/PHASE_2_M1.md`, `docs/specs/C2.md`, `docs/specs/C3.md`, and
> this report.
>
> Changed, the engine:
>
> - `include/fieldgeom/graph/graph.h`, `src/graph/graph.cpp`: a `Sweep` node is accepted in a
>   graph (`add_sweep`), with its distance class.
> - `include/fieldgeom/compile/program.h`, `src/compile/compile.cpp`: a `Sweep` leaf, its record,
>   its evaluation and its range, and the limits of the record for it.
> - `include/fieldgeom/query/query.h`, `src/query/query.cpp`: `highest_point`.
> - `bench/main.cpp`: the benchmark `c1.cusp`.
> - `CMakeLists.txt`, `tests/CMakeLists.txt`: the new files.
> - `tools/check_layering.cmake`: the module `sweep` among the geometry modules.
> - `tests/slow_tests.txt`: three of the new tests take more than 5 s.
>
> Changed, the documents: `README.md`, `CLAUDE.md`, `docs/ROADMAP.md`, `docs/TASKS.md`,
> `docs/DECISIONS.md` (U57, G85 to G94), `docs/OPEN_QUESTIONS.md`, `docs/ARCHITECTURE.md`
> (sections 2, 7.4 and 8), `docs/REFERENCES.md`, `docs/specs/C1.md`, and one line of
> `docs/reports/PHASE_1_5.md` (the Linux run for Phase 1.5 ended in success).
>
> Nothing is committed or pushed.
>

Open in VS Code: [docs/reports/PHASE_2_M1.md:234](vscode://file/C:/Users/3agamawy/fieldgeom/docs/reports/PHASE_2_M1.md:234)
<!-- context:end -->

## Connections
- [[Phase 2, milestone 1 C1 and steps 31, 32 and 33 results]] - `contains` [EXTRACTED]
- [[Sweep]] - `references` [INFERRED]
- [[highest_point()]] - `references` [INFERRED]

#graphify/document #graphify/INFERRED #community/Community_136
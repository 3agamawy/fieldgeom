---
source_file: "docs/reports/STEPS_1_TO_7.md"
type: "document"
community: "Community 143"
location: "L226"
tags:
  - graphify/document
  - graphify/EXTRACTED
  - community/Community_143
---

# Both compilers, on the final tree: 2026-12-11

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[reportsSTEPS_1_TO_7|docs/reports/STEPS_1_TO_7.md]] › Steps #1 to #7 and the first part of #20: results
> **Both compilers, on the final tree: 2026-12-11**
>
> | Run | Result |
> |---|---|
> | MSVC, full suite, after #5 alone | 544 of 544 tests |
> | clang-cl, full suite, with #5, #20, #6 and #7 | 549 of 549 tests |
> | MSVC, full suite, with #5, #20, #6 and #7 | 549 of 549 tests |
> | Format check | passes on all 214 C++ source files |
>
> The rule was a full run on both compilers after each step. For steps #1 to #4 that is what was
> done. For #5 the MSVC run finished and the clang-cl run was stopped part-way, when the owner asked
> for the web viewer. The steps after it add tests, Python and a build check and change no engine
> source, so their own tests were run on MSVC one by one, and then both compilers ran once on the
> final tree. The suite went from 504 tests before step #1 to 549.
>
> **On the GPU** (GTX 1080), in these steps: the record of step #1 named alike by the processor and
> the GPU at 46,000 points; 0 of 46,000 answers outside their bound 2,000 mm from the origin (#2); 0
> wrong ranges in 9.5 million for the rounding header (#3); 0 of 14,000 answers unlike when a
> primitive is moved or turned onto itself, and 0 of 10,000 for a rewritten design (#4); 0 of 24,000
> answers changed by other node ids (#6).
>

Open in VS Code: [docs/reports/STEPS_1_TO_7.md:226](vscode://file/C:/Users/3agamawy/fieldgeom/docs/reports/STEPS_1_TO_7.md:226)
<!-- context:end -->

## Connections
- [[Steps 1 to 7 and the first part of 20 results]] - `contains` [EXTRACTED]

#graphify/document #graphify/EXTRACTED #community/Community_143
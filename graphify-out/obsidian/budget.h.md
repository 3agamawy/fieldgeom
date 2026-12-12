---
source_file: "include/fieldgeom/eval/budget.h"
type: "code"
community: "Community 185"
location: "L1"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_185
---

# budget.h

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

File [include/fieldgeom/eval/budget.h](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/eval/budget.h) · 79 lines

Recent commits:

- 2026-12-11 · `203cdb1b1` · Phase 2, first milestone: the first cut, stock states, frames, and limits of memory and time

Opening comment:

```cpp
// Sign convention: NEGATIVE inside. Units: millimetres.
//
// Answering a batch of points within limits of memory and of time, so that nothing fails
// silently (docs/specs/PHASE_2_M1.md, step #33). A fast evaluator, such as one on the GPU, is
// asked a tile of points at a time, as many as fit the memory it may take. What it cannot answer
// goes to the reference on the processor. A fault of the fast evaluator is caught, the tile it
// happened in is answered again by the reference, and the fast evaluator is not used again in
// that job. A job that runs out of its seconds stops with what it has: a point that was not
// done is marked so and has the status Unknown. It is never filled in.
//
// Every point ends with an answer and where it came from, or with the reason it has none.
```

> [!abstract]- Full source (79 lines)
> ```cpp
> // Sign convention: NEGATIVE inside. Units: millimetres.
> //
> // Answering a batch of points within limits of memory and of time, so that nothing fails
> // silently (docs/specs/PHASE_2_M1.md, step #33). A fast evaluator, such as one on the GPU, is
> // asked a tile of points at a time, as many as fit the memory it may take. What it cannot answer
> // goes to the reference on the processor. A fault of the fast evaluator is caught, the tile it
> // happened in is answered again by the reference, and the fast evaluator is not used again in
> // that job. A job that runs out of its seconds stops with what it has: a point that was not
> // done is marked so and has the status Unknown. It is never filled in.
> //
> // Every point ends with an answer and where it came from, or with the reason it has none.
> #pragma once
>
> #include <cstdint>
> #include <functional>
> #include <span>
> #include <string>
> #include <vector>
>
> #include "fieldgeom/core/vec.h"
> #include "fieldgeom/eval/evaluator.h"
>
> namespace fg::eval {
>
> struct Limits {
>   std::uint64_t memory = 0;  // bytes the fast evaluator may take at once. 0: no limit
>   double seconds = 0.0;      // for the whole batch. 0: no limit
>   // Of every tile the fast evaluator answered, this many points are asked of the reference as
>   // well. A pair of one status that is farther apart than its bounds allow is a fault. 0: no
>   // such check.
>   std::uint32_t recheck = 0;
>   // The reference answers this many points between two looks at the clock.
>   std::uint32_t reference_tile = 1024;
> };
>
> // What the fast evaluator needs: bytes whatever the number of points, and bytes for every point
> // of a tile. Asked before anything is sent to it.
> struct Cost {
>   std::uint64_t fixed = 0;
>   std::uint64_t per_point = 0;
> };
>
> enum class Origin : std::uint8_t { Fast, Reference, NotDone };
> enum class Missing : std::uint8_t { Nothing, OutOfTime, Cancelled };
> constexpr const char* to_string(Origin o) {
>   return o == Origin::Fast ? "fast" : o == Origin::Reference ? "reference" : "not done";
> }
> constexpr const char* to_string(Missing m) {
>   return m == Missing::Nothing ? "nothing" : m == Missing::OutOfTime ? "out of time" : "cancelled";
> }
>
> struct Budgeted {
>   std::vector<Sample> samples;    // by point. Status Unknown where the point was not done
>   std::vector<Origin> origin;     // by point: who answered it
>   std::vector<Missing> missing;   // by point: why it has no answer, or Nothing
>   std::uint64_t needed = 0;       // bytes the fast evaluator would take for all points at once
>   std::uint64_t tile_points = 0;  // the points of one tile. 0: the fast evaluator was not used
>   std::uint64_t tiles = 0;        // tiles the fast evaluator answered
>   std::uint64_t peak = 0;         // bytes of the largest of them
>   std::uint64_t fast = 0;         // points by origin
>   std::uint64_t reference = 0;
>   std::uint64_t not_done = 0;
>   // Why the reference answered points, when it did: no fast evaluator, no memory for one point,
>   // or a fault. Empty when the fast evaluator answered every point it was asked.
>   std::string why_reference;
>   std::vector<std::string> faults;  // each fault that was caught, in words
>   double seconds = 0.0;
> };
>
> // Seconds since any fixed moment. The default is the steady clock of the computer.
> using Clock = std::function<double()>;
>
> // `fast` may be null: then the reference answers everything, and says so.
> Budgeted evaluate_within(const Evaluator* fast, const Cost& cost, const Evaluator& reference,
>                          std::span<const Vec3> points, const EvalOptions& options,
>                          const Limits& limits, const std::function<bool()>& cancelled = {},
>                          const Clock& clock = {});
>
> }  // namespace fg::eval
> ```
<!-- context:end -->

## Connections
- [[Budgeted]] - `contains` [EXTRACTED]
- [[Clock_2]] - `contains` [EXTRACTED]
- [[Cost]] - `contains` [EXTRACTED]
- [[Limits]] - `contains` [EXTRACTED]
- [[Missing]] - `contains` [EXTRACTED]
- [[Origin]] - `contains` [EXTRACTED]
- [[budget.cpp]] - `imports` [EXTRACTED]
- [[budget_test.cpp]] - `imports` [EXTRACTED]
- [[cstdint]] - `imports` [EXTRACTED]
- [[evaluator.h]] - `imports` [EXTRACTED]
- [[functional]] - `imports` [EXTRACTED]
- [[span_51]] - `imports` [EXTRACTED]
- [[string_148]] - `imports` [EXTRACTED]
- [[to_string()_5]] - `contains` [EXTRACTED]
- [[vec.h]] - `imports` [EXTRACTED]
- [[vector_167]] - `imports` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_185
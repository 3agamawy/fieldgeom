---
source_file: "src/eval/budget.cpp"
type: "code"
community: "Community 225"
location: "L1"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_225
---

# budget.cpp

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

File [src/eval/budget.cpp](vscode://file/C:/Users/3agamawy/fieldgeom/src/eval/budget.cpp) · 139 lines

Recent commits:

- 2026-12-11 · `203cdb1b1` · Phase 2, first milestone: the first cut, stock states, frames, and limits of memory and time

Opening comment:

```cpp
// Sign convention: NEGATIVE inside. Units: millimetres.
```

> [!abstract]- Full source (139 lines)
> ```cpp
> // Sign convention: NEGATIVE inside. Units: millimetres.
> #include "fieldgeom/eval/budget.h"
>
> #include <algorithm>
> #include <chrono>
> #include <cmath>
> #include <exception>
>
> namespace fg::eval {
>
> namespace {
>
> double steady() {
>   return std::chrono::duration<double>(std::chrono::steady_clock::now().time_since_epoch()).count();
> }
>
> std::string in_words(const Sample& s) {
>   return std::to_string(s.value) + " give or take " + std::to_string(s.error_bound) + " (" +
>          to_string(s.status) + ")";
> }
>
> }  // namespace
>
> Budgeted evaluate_within(const Evaluator* fast, const Cost& cost, const Evaluator& reference,
>                          std::span<const Vec3> points, const EvalOptions& options,
>                          const Limits& limits, const std::function<bool()>& cancelled,
>                          const Clock& clock) {
>   const std::size_t n = points.size();
>   const auto now = [&] { return clock ? clock() : steady(); };
>   const double start = now();
>   Budgeted out;
>   out.samples.assign(n, Sample{});
>   out.origin.assign(n, Origin::NotDone);
>   out.missing.assign(n, Missing::Nothing);
>   out.needed = cost.fixed + cost.per_point * n;
>
>   std::size_t tile = 0;
>   if (fast == nullptr) {
>     out.why_reference = "there is no fast evaluator";
>   } else if (limits.memory != 0 && cost.fixed + cost.per_point > limits.memory) {
>     out.why_reference =
>         "not enough memory for one point: " + std::to_string(cost.fixed + cost.per_point) +
>         " bytes needed, " + std::to_string(limits.memory) + " allowed";
>     fast = nullptr;
>   } else {
>     tile = (limits.memory == 0 || cost.per_point == 0)
>                ? n
>                : static_cast<std::size_t>(
>                      std::min<std::uint64_t>(n, (limits.memory - cost.fixed) / cost.per_point));
>     out.tile_points = tile;
>   }
>   const std::size_t small = std::max<std::size_t>(1, limits.reference_tile);
>
>   // Why the batch has to stop here, or Nothing.
>   const auto stop = [&]() {
>     if (cancelled && cancelled()) return Missing::Cancelled;
>     if (limits.seconds > 0.0 && now() - start >= limits.seconds) return Missing::OutOfTime;
>     return Missing::Nothing;
>   };
>   // Points [from, to) on the reference, a few at a time. Returns where it stopped.
>   const auto on_reference = [&](std::size_t from, std::size_t to) {
>     while (from < to) {
>       if (stop() != Missing::Nothing) break;
>       const std::size_t len = std::min(small, to - from);
>       reference.eval(points.subspan(from, len), options,
>                      std::span<Sample>(out.samples).subspan(from, len));
>       std::fill_n(out.origin.begin() + static_cast<std::ptrdiff_t>(from), len, Origin::Reference);
>       from += len;
>     }
>     return from;
>   };
>
>   std::size_t at = 0;
>   while (at < n) {
>     const Missing why = stop();
>     if (why != Missing::Nothing) break;
>     if (fast == nullptr) {
>       at = on_reference(at, n);
>       break;
>     }
>     const std::size_t len = std::min(std::max<std::size_t>(tile, 1), n - at);
>     const std::span<Sample> answers = std::span<Sample>(out.samples).subspan(at, len);
>     std::string fault;
>     try {
>       fast->eval(points.subspan(at, len), options, answers);
>       // Some of its answers are asked of the reference too. Both answer the same field, so two
>       // answers of one status cannot be farther apart than their bounds together.
>       for (std::uint32_t k = 0; k < limits.recheck && fault.empty(); ++k) {
>         const std::size_t i = std::min(
>             len - 1,
>             static_cast<std::size_t>((k + 0.5) * static_cast<double>(len) / limits.recheck));
>         Sample again;
>         reference.eval(points.subspan(at + i, 1), options, std::span<Sample>(&again, 1));
>         const Sample& got = answers[i];
>         const bool both = got.status == again.status && got.status != Status::Unknown;
>         const double apart = std::fabs(got.value - again.value);
>         const double room = got.error_bound + again.error_bound + options.within_mm;
>         if (!std::isfinite(got.value) || !(got.error_bound >= 0.0) || (both && !(apart <= room))) {
>           fault = "point " + std::to_string(at + i) + ": the fast evaluator says " + in_words(got) +
>                   ", the reference " + in_words(again);
>         }
>       }
>     } catch (const std::exception& e) {
>       fault = e.what();
>     } catch (...) {
>       fault = "a fault without a description";
>     }
>     if (!fault.empty()) {
>       // Nothing of this tile is kept, and the fast evaluator is not asked again.
>       out.faults.push_back("tile " + std::to_string(out.tiles) + ": " + fault);
>       out.why_reference = "a fault of the fast evaluator: " + fault;
>       std::fill(answers.begin(), answers.end(), Sample{});
>       fast = nullptr;
>       continue;
>     }
>     std::fill_n(out.origin.begin() + static_cast<std::ptrdiff_t>(at), len, Origin::Fast);
>     ++out.tiles;
>     out.peak = std::max<std::uint64_t>(out.peak, cost.fixed + cost.per_point * len);
>     at += len;
>   }
>
>   const Missing why = at < n
>                           ? (stop() == Missing::Cancelled ? Missing::Cancelled : Missing::OutOfTime)
>                           : Missing::Nothing;
>   for (std::size_t i = 0; i < n; ++i) {
>     if (out.origin[i] == Origin::NotDone) {
>       out.samples[i] = Sample{};  // status Unknown: never filled in
>       out.missing[i] = why;
>       ++out.not_done;
>     } else {
>       out.fast += out.origin[i] == Origin::Fast;
>       out.reference += out.origin[i] == Origin::Reference;
>     }
>   }
>   out.seconds = now() - start;
>   return out;
> }
>
> }  // namespace fg::eval
> ```
<!-- context:end -->

## Connections
- [[algorithm]] - `imports` [EXTRACTED]
- [[budget.h]] - `imports` [EXTRACTED]
- [[chrono]] - `imports` [EXTRACTED]
- [[cmath]] - `imports` [EXTRACTED]
- [[evaluate_within()]] - `contains` [EXTRACTED]
- [[exception]] - `imports` [EXTRACTED]
- [[in_words()]] - `contains` [EXTRACTED]
- [[steady()]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_225
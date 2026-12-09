---
source_file: "src/gpu/score.cpp"
type: "code"
community: "Community 345"
location: "L1"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_345
---

# score.cpp

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

File [src/gpu/score.cpp](vscode://file/C:/Users/3agamawy/fieldgeom/src/gpu/score.cpp) · 90 lines

Recent commits:

- 2026-12-08 · `0b23567a3` · Simulations as a job of the engine and from Python, and a quicker table
- 2026-12-07 · `6a9ea8b64` · The formula of a design runs on the GPU, many designs at once
- 2026-12-07 · `7bd63ef99` · bricks: several solids answered as one, and a second look in float64
- 2026-12-07 · `c74b6f08b` · gpu: scores of simulated motions, worked out on one or several cards

Opening comment:

```cpp
// Sign convention: NEGATIVE inside (union = min). Units: millimetres.
```

> [!abstract]- Full source (90 lines)
> ```cpp
> // Sign convention: NEGATIVE inside (union = min). Units: millimetres.
> #include <algorithm>
> #include <atomic>
> #include <chrono>
> #include <thread>
>
> #include "fieldgeom/gpu/brick_engine.h"
>
> namespace fg::gpu {
>
> using brep::brick::Open;
> using brep::brick::Score;
>
> bool score(std::span<BrickEngine* const> engines, std::span<const brep::Stand> solids,
>            std::span<const brep::brick::Ball> body, const brep::brick::Poses& poses,
>            float tolerance, std::vector<Score>& runs, unsigned threads, ScoreReport& report,
>            std::string& why, const brep::brick::Go& go) {
>   using Clock = std::chrono::steady_clock;
>   const auto since = [](Clock::time_point from) {
>     return std::chrono::duration<double>(Clock::now() - from).count();
>   };
>   const Clock::time_point start = Clock::now();
>   report = {};
>   why = engines.empty() ? "no graphics card was given"
>                         : brep::check_poses(body, poses, runs.size(), engines[0]->designs());
>   for (const BrickEngine* e : engines) {
>     if (e->designs() != engines[0]->designs()) why = "the cards do not hold the same designs";
>   }
>   if (!why.empty()) {
>     return false;
>   }
>   constexpr std::size_t kShare = std::size_t{1} << 18;
>   std::atomic<std::size_t> next{0};
>   std::atomic<bool> stopped{false};
>   const TakePoses take = [&](std::size_t& first, std::size_t& count) {
>     if (go && !go(std::min(1.0, static_cast<double>(next) / static_cast<double>(poses.size())))) {
>       stopped = true;
>     }
>     if (stopped) {
>       return false;
>     }
>     first = next.fetch_add(kShare);
>     count = first < poses.size() ? std::min(kShare, poses.size() - first) : 0;
>     return count != 0;
>   };
>   struct Part {
>     std::vector<Score> runs;
>     std::vector<Open> open;
>     std::string why;
>     bool good = false;
>   };
>   std::vector<Part> parts(engines.size());
>   const auto work = [&](std::size_t i) {
>     Part& part = parts[i];
>     part.runs.resize(runs.size());
>     part.good = engines[i]->score(body, poses, tolerance, take, part.runs, part.open, part.why);
>   };
>   std::vector<std::thread> pool;
>   for (std::size_t i = 1; i < engines.size(); ++i) {
>     pool.emplace_back(work, i);
>   }
>   work(0);
>   for (std::thread& t : pool) {
>     t.join();
>   }
>   if (stopped) {
>     why.clear();
>     return false;
>   }
>   std::fill(runs.begin(), runs.end(), Score{});
>   std::vector<Open> open;
>   for (const Part& part : parts) {
>     if (!part.good) {
>       why = part.why;  // its poses are missing
>       return false;
>     }
>     for (std::size_t i = 0; i < runs.size(); ++i) {
>       merge(runs[i], part.runs[i]);
>     }
>     open.insert(open.end(), part.open.begin(), part.open.end());
>   }
>   const Clock::time_point settling = Clock::now();
>   report.open = open.size();
>   report.asked = brep::settle(solids, body, poses, tolerance, runs, open, threads);
>   report.settling = since(settling);
>   report.seconds = since(start);
>   return true;
> }
>
> }  // namespace fg::gpu
> ```
<!-- context:end -->

## Connections
- [[algorithm]] - `imports` [EXTRACTED]
- [[atomic_2]] - `imports` [EXTRACTED]
- [[brick_engine.h]] - `imports` [EXTRACTED]
- [[chrono]] - `imports` [EXTRACTED]
- [[score()_1]] - `contains` [EXTRACTED]
- [[thread_5]] - `imports` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_345
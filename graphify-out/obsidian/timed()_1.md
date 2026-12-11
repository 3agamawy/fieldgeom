---
source_file: "bench/freeform_trial.cpp"
type: "code"
community: "Community 287"
location: "L376"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_287
---

# timed()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[freeform_trial.cpp]] · [bench/freeform_trial.cpp:376](vscode://file/C:/Users/3agamawy/fieldgeom/bench/freeform_trial.cpp:376)

```cpp
template <class Work>
double timed(std::size_t n, const Work& work) {
  const Clock::time_point start = Clock::now();
  std::vector<std::thread> pool;
  for (unsigned k = 0; k < kThreads; ++k) {
    pool.emplace_back([&work, k, n] {
      for (std::size_t i = k; i < n; i += kThreads) {
        work(i);
      }
    });
  }
  for (std::thread& t : pool) {
    t.join();
  }
  return std::chrono::duration<double>(Clock::now() - start).count();
}
```
<!-- context:end -->

## Connections
- [[freeform_trial.cpp]] - `contains` [EXTRACTED]
- [[measure()_1]] - `calls` [EXTRACTED]
- [[run()_4]] - `calls` [EXTRACTED]
- [[size_t_37]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_287
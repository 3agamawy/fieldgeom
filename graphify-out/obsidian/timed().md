---
source_file: "bench/speed_check.cpp"
type: "code"
community: "Community 162"
location: "L45"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_162
---

# timed()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[speed_check.cpp]] · [bench/speed_check.cpp:45](vscode://file/C:/Users/3agamawy/fieldgeom/bench/speed_check.cpp:45)

```cpp
template <class Work>
double timed(unsigned threads, std::size_t n, const Work& work) {
  const Clock::time_point start = Clock::now();
  std::vector<std::thread> pool;
  const auto part = [&](std::size_t k) {
    for (std::size_t i = k; i < n; i += threads) {
      work(i);
    }
  };
  for (unsigned k = 1; k < threads; ++k) {
    pool.emplace_back(part, k);
  }
  part(0);
  for (std::thread& t : pool) {
    t.join();
  }
  return since(start);
}
```
<!-- context:end -->

## Connections
- [[make_runs()]] - `calls` [EXTRACTED]
- [[run()_2]] - `calls` [EXTRACTED]
- [[simulate()]] - `calls` [EXTRACTED]
- [[since()_3]] - `calls` [EXTRACTED]
- [[size_t_14]] - `references` [EXTRACTED]
- [[speed_check.cpp]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_162
---
source_file: "src/brep/bricks_score.cpp"
type: "code"
community: "Community 29"
location: "L21"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_29
---

# on_threads()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[bricks_score.cpp]] · [src/brep/bricks_score.cpp:21](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/bricks_score.cpp:21)

```cpp
// work(part) on so many threads.
template <class F>
void on_threads(unsigned parts, const F& work) {
  std::vector<std::thread> pool;
  for (unsigned part = 1; part < parts; ++part) {
    pool.emplace_back(work, part);
  }
  work(0U);
  for (std::thread& t : pool) {
    t.join();
  }
}
```
<!-- context:end -->

## Connections
- [[bricks_score.cpp]] - `contains` [EXTRACTED]
- [[score()_1]] - `calls` [EXTRACTED]
- [[settle()_1]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_29
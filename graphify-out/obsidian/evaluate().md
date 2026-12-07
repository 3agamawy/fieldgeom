---
source_file: "src/brep/bricks_build.cpp"
type: "code"
community: "Community 205"
location: "L1285"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_205
---

# evaluate()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[bricks_build.cpp]] · [src/brep/bricks_build.cpp:1285](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/bricks_build.cpp:1285)

```cpp
void evaluate(const Bricks& bricks, std::span<const Vec3> points, std::span<brick::Answer> out,
              unsigned threads) {
  const brick::View view = bricks.view();
  const std::size_t n = std::min(points.size(), out.size());
  const std::size_t parts = std::max(1U, threads);
  const auto work = [&](std::size_t part) {
    for (std::size_t i = n * part / parts; i < n * (part + 1) / parts; ++i) {
      out[i] = brick::lookup(view, points[i].x, points[i].y, points[i].z);
    }
  };
  std::vector<std::thread> pool;
  for (std::size_t part = 1; part < parts; ++part) {
    pool.emplace_back(work, part);
  }
  work(0);
  for (std::thread& t : pool) {
    t.join();
  }
}
```
<!-- context:end -->

## Connections
- [[Answer]] - `references` [EXTRACTED]
- [[Bricks]] - `references` [EXTRACTED]
- [[Vec3]] - `references` [EXTRACTED]
- [[bricks_build.cpp]] - `contains` [EXTRACTED]
- [[span_9]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_205
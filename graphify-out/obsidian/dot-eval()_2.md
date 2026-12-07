---
source_file: "src/eval/reference.cpp"
type: "code"
community: "Community 188"
location: "L258"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_188
---

# .eval()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[reference.cpp]] · [src/eval/reference.cpp:258](vscode://file/C:/Users/3agamawy/fieldgeom/src/eval/reference.cpp:258)

```cpp
  void eval(std::span<const Vec3> points, const EvalOptions& options,
            std::span<Sample> out) const override {
    const std::size_t n = std::min(points.size(), out.size());
    // Each thread takes one stretch of the batch. A point's result depends on nothing but the
    // point, so how the batch is split cannot change it.
    const std::size_t parts = std::min<std::size_t>(threads_, std::max<std::size_t>(n, 1));
    const auto work = [&](std::size_t part) {
      Scratch scratch;
      for (std::size_t i = n * part / parts; i < n * (part + 1) / parts; ++i) {
        out[i] = evaluate_with(*program_, points[i], options, false, scratch).sample;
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
- [[EvalOptions]] - `references` [EXTRACTED]
- [[Reference]] - `method` [EXTRACTED]
- [[Sample_6]] - `references` [EXTRACTED]
- [[Vec3]] - `references` [EXTRACTED]
- [[evaluate_with()]] - `calls` [EXTRACTED]
- [[span_13]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_188
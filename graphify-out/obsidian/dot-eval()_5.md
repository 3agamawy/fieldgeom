---
source_file: "src/eval/reference.cpp"
type: "code"
community: "Community 313"
location: "L331"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_313
---

# .eval()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[reference.cpp]] · [src/eval/reference.cpp:331](vscode://file/C:/Users/3agamawy/fieldgeom/src/eval/reference.cpp:331)

```cpp
  void eval(std::span<const Vec3> points, const EvalOptions& options,
            std::span<Sample> out) const override {
    const std::size_t n = std::min(points.size(), out.size());
    // The threads take a few points at a time until none are left, so that one that met slow
    // points does not keep the others waiting. A point's result depends on nothing but the point,
    // so how the batch is shared cannot change it.
    constexpr std::size_t kFew = 16;
    const std::size_t parts =
        std::min<std::size_t>(threads_, std::max<std::size_t>((n + kFew - 1) / kFew, 1));
    std::atomic<std::size_t> next{0};
    const auto work = [&] {
      Scratch scratch;
      for (std::size_t from = next.fetch_add(kFew); from < n; from = next.fetch_add(kFew)) {
        for (std::size_t i = from; i < std::min(n, from + kFew); ++i) {
          out[i] = evaluate_with(*program_, points[i], options, false, scratch).sample;
        }
      }
    };
    std::vector<std::thread> pool;
    for (std::size_t part = 1; part < parts; ++part) {
      pool.emplace_back(work);
    }
    work();
    for (std::thread& t : pool) {
      t.join();
    }
  }
```
<!-- context:end -->

## Connections
- [[EvalOptions]] - `references` [EXTRACTED]
- [[Reference]] - `method` [EXTRACTED]
- [[Sample_22]] - `references` [EXTRACTED]
- [[Vec3]] - `references` [EXTRACTED]
- [[evaluate_with()]] - `calls` [EXTRACTED]
- [[span_26]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_313
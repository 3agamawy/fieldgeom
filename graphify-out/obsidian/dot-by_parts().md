---
source_file: "src/api/gpu_evaluator.h"
type: "code"
community: "Community 310"
location: "L56"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_310
---

# .by_parts()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::api::GpuEvaluator::by_parts` · in [[gpu_evaluator.h]] · [src/api/gpu_evaluator.h:56](vscode://file/C:/Users/3agamawy/fieldgeom/src/api/gpu_evaluator.h:56)

```cpp
  void by_parts(std::span<const Vec3> points, std::span<brep::brick::Answer> out) const;
```

Defined at [src/api/gpu_evaluator.cpp:375](vscode://file/C:/Users/3agamawy/fieldgeom/src/api/gpu_evaluator.cpp:375):

```cpp
// The points of each part through the card, the part on the card first. A part that does not go
// there, or fails there, leaves its points as they are: the whole answers them.
void GpuEvaluator::by_parts(std::span<const Vec3> points,
                            std::span<brep::brick::Answer> out) const {
  Impl& o = *impl_;
  std::vector<std::vector<std::size_t>> of(o.parts);
  for (std::size_t i = 0; i < points.size(); ++i) {
    const std::int64_t k = brep::part_of(*o.whole, o.level, points[i]);
    if (k >= 0) of[static_cast<std::size_t>(k)].push_back(i);
  }
  std::vector<Vec3> ask;
  std::vector<brep::brick::Answer> said;
  const auto not_there = [&](std::size_t k) {
    for (const std::size_t i : of[k]) out[i].face = kNotThere;
  };
  for (std::size_t step = 0; step < o.parts; ++step) {
    const std::size_t k = (o.shown < o.parts ? o.shown + step : step) % o.parts;
    if (of[k].empty()) continue;
    std::string why;
    const brep::Bricks part =
        k != o.shown ? brep::part_bricks(*o.whole, o.level, k) : brep::Bricks{};
    if (k != o.shown && o.card != nullptr && !o.card->swap(part, why)) {
      o.card = nullptr;  // what failed on it stays failed
    }
    if (o.card == nullptr) {
      o.card = gpu::BrickEngine::create(part, why, 0, o.limit);
    }
    o.shown = o.card != nullptr ? k : o.parts;
    if (o.card == nullptr) {
      o.use.why = why;
      not_there(k);
      continue;
    }
    ask.resize(of[k].size());
    said.assign(of[k].size(), brep::brick::Answer{});
    for (std::size_t j = 0; j < of[k].size(); ++j) ask[j] = points[of[k][j]];
    gpu::BrickTimes times;
    if (!o.card->evaluate(ask, said, times, why)) {
      o.use.why = why;
      o.card = nullptr;
      o.shown = o.parts;
      not_there(k);
      continue;
    }
    for (std::size_t j = 0; j < of[k].size(); ++j) out[of[k][j]] = said[j];
  }
}
```
<!-- context:end -->

## Connections
- [[dot-eval()_1]] - `calls` [INFERRED]
- [[Answer_7]] - `references` [EXTRACTED]
- [[GpuEvaluator]] - `method` [EXTRACTED]
- [[Vec3]] - `references` [EXTRACTED]
- [[gpu_evaluator.cpp]] - `contains` [EXTRACTED]
- [[span_23]] - `references` [EXTRACTED]
- [[span_24]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_310
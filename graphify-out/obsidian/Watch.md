---
source_file: "bench/face_work.cpp"
type: "code"
community: "Community 211"
location: "L35"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_211
---

# Watch

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[face_work.cpp]] · [bench/face_work.cpp:35](vscode://file/C:/Users/3agamawy/fieldgeom/bench/face_work.cpp:35)

```cpp
struct Watch final : fg::eval::Evaluator {
  const fg::eval::Evaluator& within;
  mutable std::vector<fg::Vec3> points;
  mutable std::vector<fg::eval::PatchId> patches;
  mutable fg::eval::EvalOptions last;
  mutable double seconds = 0.0;
  explicit Watch(const fg::eval::Evaluator& e) : within(e) {}
  void eval(std::span<const fg::Vec3> p, const fg::eval::EvalOptions& options,
            std::span<fg::eval::Sample> out) const override {
    const Clock::time_point start = Clock::now();
    within.eval(p, options, out);
    seconds += since(start);
    last = options;
    points.insert(points.end(), p.begin(), p.end());
    for (const fg::eval::Sample& s : out) patches.push_back(s.patch);
  }
  void range(std::span<const fg::Box3> boxes, std::span<fg::eval::Range> out) const override {
    within.range(boxes, out);
  }
  std::size_t batch() const override { return within.batch(); }
};
```
<!-- context:end -->

## Connections
- [[dot-Watch()]] - `method` [EXTRACTED]
- [[dot-batch()_2]] - `method` [EXTRACTED]
- [[dot-eval()_7]] - `method` [EXTRACTED]
- [[dot-range()_6]] - `method` [EXTRACTED]
- [[EvalOptions]] - `references` [EXTRACTED]
- [[Evaluator]] - `references` [EXTRACTED]
- [[PatchId]] - `references` [EXTRACTED]
- [[Vec3]] - `references` [EXTRACTED]
- [[evalEvaluator]] - `inherits` [EXTRACTED]
- [[face_work.cpp]] - `contains` [EXTRACTED]
- [[last_1]] - `defines` [EXTRACTED]
- [[patches_3]] - `defines` [EXTRACTED]
- [[points_15]] - `defines` [EXTRACTED]
- [[seconds_1]] - `defines` [EXTRACTED]
- [[vector_55]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_211
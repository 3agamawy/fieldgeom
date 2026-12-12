---
source_file: "tests/mesh_test.cpp"
type: "code"
community: "Community 438"
location: "L362"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_438
---

# SlowOnOneSide

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[mesh_test.cpp]] · [tests/mesh_test.cpp:362](vscode://file/C:/Users/3agamawy/fieldgeom/tests/mesh_test.cpp:362)

```cpp
// plans/P6.md, item 7. The bar moves after each piece of a question, and the pieces are cut by the
// time the points took so far. Where points that take long lie together, as near a freeform face,
// no piece may be full of them.
struct SlowOnOneSide final : fg::eval::Evaluator {
  static constexpr double kSeconds = 1.2e-4;  // for a point on the slow side
  const fg::eval::Evaluator& within;
  double from;                 // the x where the slow side begins
  mutable double longest = 0;  // seconds one call took for its slow points
  mutable std::size_t slow_points = 0;
  mutable std::size_t calls = 0;
  SlowOnOneSide(const fg::eval::Evaluator& e, double x) : within(e), from(x) {}
  void eval(std::span<const Vec3> points, const fg::eval::EvalOptions& options,
            std::span<fg::eval::Sample> out) const override {
    const auto slow = static_cast<std::size_t>(
        std::count_if(points.begin(), points.end(), [&](const Vec3& p) { return p.x > from; }));
    const double seconds = kSeconds * static_cast<double>(slow);
    std::this_thread::sleep_for(std::chrono::duration<double>(seconds));
    longest = std::max(longest, seconds);
    slow_points += slow;
    ++calls;
    within.eval(points, options, out);
  }
  void range(std::span<const fg::Box3> boxes, std::span<fg::eval::Range> out) const override {
    within.range(boxes, out);
  }
  std::size_t batch() const override { return std::size_t{1} << 14; }
};
```
<!-- context:end -->

## Connections
- [[dot-SlowOnOneSide()]] - `method` [EXTRACTED]
- [[dot-batch()_1]] - `method` [EXTRACTED]
- [[dot-eval()_8]] - `method` [EXTRACTED]
- [[dot-range()_7]] - `method` [EXTRACTED]
- [[Evaluator]] - `references` [EXTRACTED]
- [[calls_1]] - `defines` [EXTRACTED]
- [[evalEvaluator]] - `inherits` [EXTRACTED]
- [[from_11]] - `defines` [EXTRACTED]
- [[kSeconds]] - `defines` [EXTRACTED]
- [[longest]] - `defines` [EXTRACTED]
- [[mesh_test.cpp]] - `contains` [EXTRACTED]
- [[size_t_58]] - `references` [EXTRACTED]
- [[slow_points]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_438
---
source_file: "tests/mesh_test.cpp"
type: "code"
community: "Community 246"
location: "L370"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_246
---

# .eval()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[mesh_test.cpp]] · [tests/mesh_test.cpp:370](vscode://file/C:/Users/3agamawy/fieldgeom/tests/mesh_test.cpp:370)

```cpp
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
```
<!-- context:end -->

## Connections
- [[dot-eval()_3]] - `calls` [INFERRED]
- [[EvalOptions]] - `references` [EXTRACTED]
- [[Sample_27]] - `references` [EXTRACTED]
- [[SlowOnOneSide]] - `method` [EXTRACTED]
- [[Vec3]] - `references` [EXTRACTED]
- [[span_27]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_246
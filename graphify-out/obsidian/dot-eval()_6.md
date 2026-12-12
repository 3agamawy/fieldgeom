---
source_file: "tests/budget_test.cpp"
type: "code"
community: "Community 330"
location: "L26"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_330
---

# .eval()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[budget_test.cpp]] · [tests/budget_test.cpp:26](vscode://file/C:/Users/3agamawy/fieldgeom/tests/budget_test.cpp:26)

```cpp
  void eval(std::span<const Vec3> points, const eval::EvalOptions& options,
            std::span<eval::Sample> out) const override {
    const int call = calls++;
    largest = std::max(largest, points.size());
    if (call == throw_at) throw std::runtime_error("the card was lost");
    inner_->eval(points, options, out);
    if (call == wrong_at) {
      for (eval::Sample& s : out) s.value += 1.0;
    }
  }
```
<!-- context:end -->

## Connections
- [[EvalOptions]] - `references` [EXTRACTED]
- [[Planted]] - `method` [EXTRACTED]
- [[Sample_29]] - `references` [EXTRACTED]
- [[Vec3]] - `references` [EXTRACTED]
- [[span_34]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_330
---
source_file: "tests/budget_test.cpp"
type: "code"
community: "Community 330"
location: "L22"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_330
---

# Planted

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[budget_test.cpp]] · [tests/budget_test.cpp:22](vscode://file/C:/Users/3agamawy/fieldgeom/tests/budget_test.cpp:22)

```cpp
// An evaluator that answers as the reference does, and can be made to fail: at its call number
// `throw_at` it throws, and at call number `wrong_at` it gives answers that are 1 mm off.
class Planted final : public eval::Evaluator {
 public:
  explicit Planted(std::shared_ptr<const compile::Program> program)
      : inner_(eval::make_reference_evaluator(std::move(program))) {}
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
  void range(std::span<const Box3> boxes, std::span<eval::Range> out) const override {
    inner_->range(boxes, out);
  }
  mutable int calls = 0;
  mutable std::size_t largest = 0;
  int throw_at = -1;
  int wrong_at = -1;

 private:
  std::unique_ptr<eval::Evaluator> inner_;
};
```
<!-- context:end -->

## Connections
- [[dot-Planted()]] - `method` [EXTRACTED]
- [[dot-eval()_6]] - `method` [EXTRACTED]
- [[dot-range()_6]] - `method` [EXTRACTED]
- [[Evaluator]] - `inherits` [EXTRACTED]
- [[budget_test.cpp]] - `contains` [EXTRACTED]
- [[calls]] - `defines` [EXTRACTED]
- [[inner_]] - `defines` [EXTRACTED]
- [[largest]] - `defines` [EXTRACTED]
- [[size_t_48]] - `references` [EXTRACTED]
- [[throw_at]] - `defines` [EXTRACTED]
- [[unique_ptr_11]] - `references` [EXTRACTED]
- [[wrong_at]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_330
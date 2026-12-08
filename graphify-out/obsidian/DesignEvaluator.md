---
source_file: "src/api/engine.cpp"
type: "code"
community: "Community 109"
location: "L57"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_109
---

# DesignEvaluator

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[engine.cpp]] · [src/api/engine.cpp:57](vscode://file/C:/Users/3agamawy/fieldgeom/src/api/engine.cpp:57)

```cpp
// The processor's answers for a design whose faces are known. Where the formula is sure of its
// distance, that is the answer: it is quick and has the least rounding. The faces answer the rest.
class DesignEvaluator final : public eval::Evaluator {
 public:
  DesignEvaluator(const Scene& scene, unsigned threads)
      : formula_(eval::make_reference_evaluator(scene.program, threads)),
        faces_(eval::make_reference_evaluator(scene.exact, threads)) {}

  void eval(std::span<const Vec3> points, const eval::EvalOptions& options,
            std::span<eval::Sample> out) const override {
    formula_->eval(points, options, out);
    std::vector<std::size_t> open;
    std::vector<Vec3> at;
    for (std::size_t k = 0; k < points.size(); ++k) {
      if (out[k].status == eval::Status::Certified) continue;
      open.push_back(k);
      at.push_back(points[k]);
    }
    if (open.empty()) return;
    std::vector<eval::Sample> answers(open.size());
    faces_->eval(at, options, answers);
    for (std::size_t k = 0; k < open.size(); ++k) out[open[k]] = answers[k];
  }
  void range(std::span<const Box3> boxes, std::span<eval::Range> out) const override {
    faces_->range(boxes, out);
  }

 private:
  std::shared_ptr<eval::Evaluator> formula_;
  std::shared_ptr<eval::Evaluator> faces_;
};
```
<!-- context:end -->

## Connections
- [[dot-DesignEvaluator()]] - `method` [EXTRACTED]
- [[dot-eval()_4]] - `method` [EXTRACTED]
- [[dot-range()_3]] - `method` [EXTRACTED]
- [[Evaluator]] - `inherits` [EXTRACTED]
- [[engine.cpp]] - `contains` [EXTRACTED]
- [[faces_]] - `defines` [EXTRACTED]
- [[formula_]] - `defines` [EXTRACTED]
- [[shared_ptr_26]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_109
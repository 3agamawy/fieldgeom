---
source_file: "src/api/engine.cpp"
type: "code"
community: "Community 221"
location: "L82"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_221
---

# DesignEvaluator

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[engine.cpp]] · [src/api/engine.cpp:82](vscode://file/C:/Users/3agamawy/fieldgeom/src/api/engine.cpp:82)

```cpp
// The processor's answers for a design whose faces are known. Where the formula is sure of its
// distance, that is the answer: it is quick and has the least rounding. The faces answer the rest.
class DesignEvaluator final : public eval::Evaluator {
 public:
  // `boxes`: range() is about the faces, for a program that is made of them.
  DesignEvaluator(const Scene& scene, bool boxes, unsigned threads)
      : formula_(eval::make_reference_evaluator(scene.program, threads)),
        design_(scene.faces),
        boxes_(boxes),
        threads_(threads) {}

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
    if (open.empty() || !known()) return;
    std::vector<eval::Sample> answers(open.size());
    faces_->eval(at, options, answers);
    for (std::size_t k = 0; k < open.size(); ++k) {
      if (answers[k].status == eval::Status::Certified) out[open[k]] = answers[k];
    }
  }
  void range(std::span<const Box3> boxes, std::span<eval::Range> out) const override {
    (boxes_ && design_->whole() && known() ? faces_ : formula_)->range(boxes, out);
  }

 private:
  // Works out the faces when they are needed for the first time.
  bool known() const {
    const std::lock_guard<std::mutex> lock(mutex_);
    if (faces_ == nullptr && design_->get() != nullptr) {
      faces_ = eval::make_reference_evaluator(design_->get(), threads_);
    }
    return faces_ != nullptr;
  }
  std::shared_ptr<eval::Evaluator> formula_;
  std::shared_ptr<const DesignFaces> design_;
  bool boxes_;
  unsigned threads_;
  mutable std::mutex mutex_;
  mutable std::shared_ptr<eval::Evaluator> faces_;
};
```
<!-- context:end -->

## Connections
- [[dot-DesignEvaluator()]] - `method` [EXTRACTED]
- [[dot-eval()_11]] - `method` [EXTRACTED]
- [[dot-known()_2]] - `method` [EXTRACTED]
- [[dot-range()_4]] - `method` [EXTRACTED]
- [[DesignFaces]] - `references` [EXTRACTED]
- [[Evaluator]] - `inherits` [EXTRACTED]
- [[boxes__1]] - `defines` [EXTRACTED]
- [[design__1]] - `defines` [EXTRACTED]
- [[engine.cpp]] - `contains` [EXTRACTED]
- [[faces__3]] - `defines` [EXTRACTED]
- [[formula__1]] - `defines` [EXTRACTED]
- [[mutex_6]] - `references` [EXTRACTED]
- [[mutex__7]] - `defines` [EXTRACTED]
- [[shared_ptr_57]] - `references` [EXTRACTED]
- [[threads__3]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_221
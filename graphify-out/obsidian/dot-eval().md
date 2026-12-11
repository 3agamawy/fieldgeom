---
source_file: "src/api/formula_evaluator.h"
type: "code"
community: "Community 200"
location: "L30"
tags:
  - graphify/code
  - graphify/INFERRED
  - community/Community_200
---

# .eval()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::api::FormulaEvaluator::eval` · in [[formula_evaluator.h]] · [src/api/formula_evaluator.h:30](vscode://file/C:/Users/3agamawy/fieldgeom/src/api/formula_evaluator.h:30)

```cpp
  void eval(std::span<const Vec3> points, const eval::EvalOptions& options,
            std::span<eval::Sample> out) const override;
```

Defined at [src/api/formula_evaluator.cpp:65](vscode://file/C:/Users/3agamawy/fieldgeom/src/api/formula_evaluator.cpp:65):

```cpp
void FormulaEvaluator::eval(std::span<const Vec3> points, const eval::EvalOptions& options,
                            std::span<eval::Sample> out) const {
  const std::lock_guard<std::mutex> lock(mutex_);
  const std::size_t n = std::min(points.size(), out.size());
  if (n == 0) return;
  std::vector<f::Answer> answers(n);
  gpu::BrickTimes times;
  std::string why;
  bool asked = false;
  if (options.within_mm > 0.0) {
    const std::lock_guard<std::mutex> card(card_->mutex);
    asked = load(why) && card_->engine->evaluate(0, points.first(n), answers, times, why);
  }
  if (!why.empty()) use_.why = why;  // the processor answers them all
  std::vector<std::size_t> left;
  for (std::size_t i = 0; i < n; ++i) {
    const f::Answer& a = answers[i];
    const double lo = a.lo;
    const double hi = a.hi;
    // What is so near for its distance is also in the right direction, to a few degrees.
    const bool near = a.state == f::kExact || hi - lo <= 1e-3 * std::fabs(0.5 * (lo + hi));
    const bool exact = asked && near && 0.5 * (hi - lo) <= options.within_mm;
    // Without a certificate the side and one end will do.
    const bool side = asked && options.certify == eval::Certify::None && (lo > 0.0 || hi < 0.0);
    if (!exact && !side) {
      left.push_back(i);
      continue;
    }
    const compile::Formula::From from = formula_.source(a.step, a.face);
    const compile::FaceFrom face = compile::named(scene_->program->leaves[from.leaf], from.face);
    eval::Sample& s = out[i];
    s.value = exact ? 0.5 * (lo + hi) : (lo > 0.0 ? lo : hi);
    s.error_bound = exact ? 0.5 * (hi - lo) : 0.0;
    s.gradient = options.gradient ? Vec3{a.gx, a.gy, a.gz} : Vec3{};
    s.patch = {face.source.v, face.face, face.instance};
    s.status = exact ? eval::Status::Certified : eval::Status::BoundOnly;
  }
  use_.points += n;
  if (left.empty()) return;
  const Clock::time_point start = Clock::now();
  std::vector<Vec3> ask;
  std::vector<eval::Sample> said(left.size());
  for (const std::size_t i : left) ask.push_back(points[i]);
  if (asked && faces_ != nullptr && options.certify != eval::Certify::None) {
    waited_ += left.size();
    const std::shared_ptr<GpuEvaluator> bricks =
        waited_ > kMany ? faces_->get(why) : faces_->made();
    if (bricks != nullptr) {
      const GpuUse before = bricks->use();
      bricks->eval(ask, options, said);
      for (std::size_t k = 0; k < left.size(); ++k) out[left[k]] = said[k];
      const GpuUse after = bricks->use();
      use_.left += after.left - before.left;
      (use_.left_by += after.left_by) -= before.left_by;
      use_.asking += since(start);
      return;
    }
  }
  use_.left += left.size();
  // The formula's interval was too wide for what was allowed, nothing was allowed, or the card
  // failed.
  GpuUse::LeftBy& by = use_.left_by;
  (asked ? by.wide : (options.within_mm > 0.0 ? by.failed : by.exact)) += left.size();
  reference_->eval(ask, options, said);
  std::vector<std::size_t> open;
  ask.clear();
  for (std::size_t k = 0; k < left.size(); ++k) {
    out[left[k]] = said[k];
    if (faces_ != nullptr && options.certify != eval::Certify::None &&
        said[k].status != eval::Status::Certified) {
      open.push_back(left[k]);
      ask.push_back(points[left[k]]);
    }
  }
  if (!open.empty() && scene_->exact() != nullptr) {
    if (exact_ == nullptr) exact_ = eval::make_reference_evaluator(scene_->exact(), threads_);
    said.resize(open.size());
    exact_->eval(ask, options, said);
    for (std::size_t k = 0; k < open.size(); ++k) {
      if (said[k].status == eval::Status::Certified) out[open[k]] = said[k];
```
<!-- context:end -->

## Connections
- [[dot-eval()_1]] - `calls` [INFERRED]
- [[dot-eval()_3]] - `calls` [INFERRED]
- [[dot-evaluate()_1]] - `calls` [INFERRED]
- [[dot-exact()_1]] - `calls` [INFERRED]
- [[dot-get()_1]] - `calls` [INFERRED]
- [[dot-load()_1]] - `calls` [INFERRED]
- [[dot-made()]] - `calls` [INFERRED]
- [[EvalOptions]] - `references` [EXTRACTED]
- [[FormulaEvaluator]] - `method` [EXTRACTED]
- [[GpuEvaluator]] - `references` [INFERRED]
- [[Sample_14]] - `references` [EXTRACTED]
- [[Vec3]] - `references` [EXTRACTED]
- [[formula_evaluator.cpp]] - `contains` [EXTRACTED]
- [[since()_9]] - `calls` [EXTRACTED]
- [[span_13]] - `references` [EXTRACTED]

#graphify/code #graphify/INFERRED #community/Community_200
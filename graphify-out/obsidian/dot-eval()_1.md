---
source_file: "src/api/gpu_evaluator.h"
type: "code"
community: "Community 310"
location: "L41"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_310
---

# .eval()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::api::GpuEvaluator::eval` · in [[gpu_evaluator.h]] · [src/api/gpu_evaluator.h:41](vscode://file/C:/Users/3agamawy/fieldgeom/src/api/gpu_evaluator.h:41)

```cpp
  void eval(std::span<const Vec3> points, const eval::EvalOptions& options,
            std::span<eval::Sample> out) const override;
```

Defined at [src/api/gpu_evaluator.cpp:294](vscode://file/C:/Users/3agamawy/fieldgeom/src/api/gpu_evaluator.cpp:294):

```cpp
void GpuEvaluator::eval(std::span<const Vec3> points, const eval::EvalOptions& options,
                        std::span<eval::Sample> out) const {
  const std::lock_guard<std::mutex> lock(impl_->mutex);
  const std::size_t n = std::min(points.size(), out.size());
  if (n == 0) return;
  std::vector<brep::brick::Answer> answers(n);
  std::string why;
  std::uint64_t* all_left = nullptr;  // one reason for every point
  if (!(options.within_mm > 0.0)) {
    all_left = &impl_->use.left_by.exact;  // the reference answers them all
  } else if (impl_->whole != nullptr) {
    by_parts(points.first(n), answers);
  } else if (gpu::BrickTimes times; !impl_->card->evaluate(points.first(n), answers, times, why)) {
    std::fill(answers.begin(), answers.end(), brep::brick::Answer{});
    all_left = &impl_->use.left_by.failed;
    if (!why.empty()) impl_->use.why = why;  // the reference answers them all
  }
  // What the caller allows is on top of the gaps of the file, which the reference's own bound
  // holds too (mark 41 of specs/STEP4.md). The bound that is stated holds both: of one solid,
  // the gaps that can matter at the point; of several, the largest of them all.
  const auto good = [&](const brep::brick::Answer& a) {
    return a.state == brep::brick::kCertified && static_cast<double>(a.bound) <= options.within_mm;
  };
  const auto gaps = [&](std::size_t i, const brep::brick::Answer& a) {
    if (impl_->alone == nullptr) return impl_->slack;
    // No nearer than the reference's own upper end, which is within its rounding of the truth.
    const double upper = std::fabs(static_cast<double>(a.value)) + static_cast<double>(a.bound) +
                         1e-6 * (1.0 + std::fabs(static_cast<double>(a.value)));
    return impl_->alone->gaps_near(to_local(impl_->alone_at, points[i]), upper);
  };
  const auto take = [&](std::size_t i, const brep::brick::Answer& a) {
    const compile::FaceFrom face =
        compile::named(impl_->program->leaves[impl_->leaf[a.solid]], a.face);
    eval::Sample& s = out[i];
    s.value = a.value;
    s.error_bound = static_cast<double>(a.bound) + gaps(i, a);
    s.gradient = options.gradient ? Vec3{a.gx, a.gy, a.gz} : Vec3{};
    s.patch = {face.source.v, face.face, face.instance};
    s.status = eval::Status::Certified;
  };
  std::vector<std::size_t> left;
  for (std::size_t i = 0; i < n; ++i) {
    if (all_left == nullptr && good(answers[i])) {
      take(i, answers[i]);
    } else {
      left.push_back(i);
      if (all_left == nullptr) count_left(impl_->use.left_by, answers[i]);
    }
  }
  if (all_left != nullptr) *all_left += left.size();
  impl_->use.points += n;
  impl_->use.left += left.size();
  if (left.empty()) return;
  if (impl_->whole != nullptr && options.within_mm > 0.0) {
    // What a part left, the whole bricks answer here with the bits the card would have given.
    std::vector<Vec3> ask(left.size());
    std::vector<brep::brick::Answer> said(left.size());
    for (std::size_t k = 0; k < left.size(); ++k) ask[k] = points[left[k]];
    brep::evaluate(*impl_->whole, ask, said, impl_->threads);
    std::size_t still = 0;
    for (std::size_t k = 0; k < left.size(); ++k) {
      if (good(said[k])) {
        take(left[k], said[k]);
      } else {
        left[still++] = left[k];
      }
    }
    left.resize(still);
    if (left.empty()) return;
  }
  const Clock::time_point start = Clock::now();
  std::vector<Vec3> ask(left.size());
  std::vector<eval::Sample> said(left.size());
  for (std::size_t k = 0; k < left.size(); ++k) ask[k] = points[left[k]];
  impl_->reference->eval(ask, options, said);
  for (std::size_t k = 0; k < left.size(); ++k) out[left[k]] = said[k];
  impl_->use.asking += std::chrono::duration<double>(Clock::now() - start).count();
}
```
<!-- context:end -->

## Connections
- [[dot-by_parts()]] - `calls` [INFERRED]
- [[dot-eval()]] - `calls` [INFERRED]
- [[EvalOptions]] - `references` [EXTRACTED]
- [[GpuEvaluator]] - `method` [EXTRACTED]
- [[Sample_18]] - `references` [EXTRACTED]
- [[Sample_20]] - `references` [EXTRACTED]
- [[Vec3]] - `references` [EXTRACTED]
- [[count_left()]] - `calls` [EXTRACTED]
- [[gpu_evaluator.cpp]] - `contains` [EXTRACTED]
- [[span_23]] - `references` [EXTRACTED]
- [[span_24]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_310
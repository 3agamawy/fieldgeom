---
source_file: "src/api/formula_evaluator.cpp"
type: "code"
community: "Community 294"
location: "L1"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_294
---

# formula_evaluator.cpp

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

File [src/api/formula_evaluator.cpp](vscode://file/C:/Users/3agamawy/fieldgeom/src/api/formula_evaluator.cpp) · 158 lines

Recent commits:

- 2026-12-11 · `1777200ea` · Phase 1 up to Gate 1: steps 1 to 7, shapes in Python, viewer sizes, five planned steps
- 2026-12-09 · `c1bba184b` · Count the points the card leaves to the processor by reason
- 2026-12-08 · `3dae35261` · Exact distances at edges from a design's formula, and a map of which shapes matter where
- 2026-12-08 · `0b23567a3` · Simulations as a job of the engine and from Python, and a quicker table
- 2026-12-07 · `890eb22b3` · A design is answered by its formula first, and its table is made when needed

Opening comment:

```cpp
// Sign convention: NEGATIVE inside (union = min). Units: millimetres.
```

> [!abstract]- Full source (158 lines)
> ```cpp
> // Sign convention: NEGATIVE inside (union = min). Units: millimetres.
> #include "formula_evaluator.h"
>
> #include <algorithm>
> #include <chrono>
> #include <cmath>
> #include <utility>
> #include <vector>
>
> namespace fg::api {
> namespace {
>
> using Clock = std::chrono::steady_clock;
> namespace f = prim::formula;
>
> // The processor takes about as long for this many points as the faces take to get to the card.
> constexpr std::size_t kMany = 4096;
>
> double since(Clock::time_point from) {
>   return std::chrono::duration<double>(Clock::now() - from).count();
> }
>
> }  // namespace
>
> std::shared_ptr<FormulaEvaluator> FormulaEvaluator::create(std::shared_ptr<const Scene> scene,
>                                                            std::shared_ptr<DesignBricks> faces,
>                                                            unsigned threads,
>                                                            std::shared_ptr<FormulaCard> card,
>                                                            std::string& why) {
>   const Clock::time_point start = Clock::now();
>   auto out = std::make_shared<FormulaEvaluator>();
>   if (!compile::make_formula(*scene->program, out->formula_, why)) return nullptr;
>   compile::make_edges(*scene->program, out->formula_);
>   out->card_ = std::move(card);
>   {
>     const std::lock_guard<std::mutex> lock(out->card_->mutex);
>     out->id_ = out->card_->next++;
>     if (!out->load(why)) return nullptr;
>     out->use_.device = out->card_->engine->device();
>   }
>   out->reference_ = eval::make_reference_evaluator(scene->program, threads);
>   out->scene_ = std::move(scene);
>   out->threads_ = threads;
>   out->faces_ = std::move(faces);
>   out->use_.used = true;
>   out->use_.preparing = since(start);
>   return out;
> }
>
> bool FormulaEvaluator::load(std::string& why) const {
>   FormulaCard& c = *card_;
>   if (c.engine == nullptr) c.engine = gpu::BrickEngine::empty(why);
>   if (c.engine == nullptr) return false;
>   if (c.loaded == id_) return true;
>   c.loaded = 0;
>   const f::View view = formula_.view();
>   if (!c.engine->designs(std::span(&view, 1), why)) {
>     c.engine = nullptr;  // one that failed once is of no use
>     return false;
>   }
>   c.loaded = id_;
>   return true;
> }
>
> void FormulaEvaluator::eval(std::span<const Vec3> points, const eval::EvalOptions& options,
>                             std::span<eval::Sample> out) const {
>   const std::lock_guard<std::mutex> lock(mutex_);
>   const std::size_t n = std::min(points.size(), out.size());
>   if (n == 0) return;
>   std::vector<f::Answer> answers(n);
>   gpu::BrickTimes times;
>   std::string why;
>   bool asked = false;
>   if (options.within_mm > 0.0) {
>     const std::lock_guard<std::mutex> card(card_->mutex);
>     asked = load(why) && card_->engine->evaluate(0, points.first(n), answers, times, why);
>   }
>   if (!why.empty()) use_.why = why;  // the processor answers them all
>   std::vector<std::size_t> left;
>   for (std::size_t i = 0; i < n; ++i) {
>     const f::Answer& a = answers[i];
>     const double lo = a.lo;
>     const double hi = a.hi;
>     // What is so near for its distance is also in the right direction, to a few degrees.
>     const bool near = a.state == f::kExact || hi - lo <= 1e-3 * std::fabs(0.5 * (lo + hi));
>     const bool exact = asked && near && 0.5 * (hi - lo) <= options.within_mm;
>     // Without a certificate the side and one end will do.
>     const bool side = asked && options.certify == eval::Certify::None && (lo > 0.0 || hi < 0.0);
>     if (!exact && !side) {
>       left.push_back(i);
>       continue;
>     }
>     const compile::Formula::From from = formula_.source(a.step, a.face);
>     eval::Sample& s = out[i];
>     s.value = exact ? 0.5 * (lo + hi) : (lo > 0.0 ? lo : hi);
>     s.error_bound = exact ? 0.5 * (hi - lo) : 0.0;
>     s.gradient = options.gradient ? Vec3{a.gx, a.gy, a.gz} : Vec3{};
>     s.patch = compile::patch_of(scene_->program->leaves[from.leaf], from.face);
>     s.status = exact ? eval::Status::Certified : eval::Status::BoundOnly;
>   }
>   use_.points += n;
>   if (left.empty()) return;
>   const Clock::time_point start = Clock::now();
>   std::vector<Vec3> ask;
>   std::vector<eval::Sample> said(left.size());
>   for (const std::size_t i : left) ask.push_back(points[i]);
>   if (asked && faces_ != nullptr && options.certify != eval::Certify::None) {
>     waited_ += left.size();
>     const std::shared_ptr<GpuEvaluator> bricks =
>         waited_ > kMany ? faces_->get(why) : faces_->made();
>     if (bricks != nullptr) {
>       const GpuUse before = bricks->use();
>       bricks->eval(ask, options, said);
>       for (std::size_t k = 0; k < left.size(); ++k) out[left[k]] = said[k];
>       const GpuUse after = bricks->use();
>       use_.left += after.left - before.left;
>       (use_.left_by += after.left_by) -= before.left_by;
>       use_.asking += since(start);
>       return;
>     }
>   }
>   use_.left += left.size();
>   // The formula's interval was too wide for what was allowed, nothing was allowed, or the card
>   // failed.
>   GpuUse::LeftBy& by = use_.left_by;
>   (asked ? by.wide : (options.within_mm > 0.0 ? by.failed : by.exact)) += left.size();
>   reference_->eval(ask, options, said);
>   std::vector<std::size_t> open;
>   ask.clear();
>   for (std::size_t k = 0; k < left.size(); ++k) {
>     out[left[k]] = said[k];
>     if (faces_ != nullptr && options.certify != eval::Certify::None &&
>         said[k].status != eval::Status::Certified) {
>       open.push_back(left[k]);
>       ask.push_back(points[left[k]]);
>     }
>   }
>   if (!open.empty() && scene_->exact() != nullptr) {
>     if (exact_ == nullptr) exact_ = eval::make_reference_evaluator(scene_->exact(), threads_);
>     said.resize(open.size());
>     exact_->eval(ask, options, said);
>     for (std::size_t k = 0; k < open.size(); ++k) {
>       if (said[k].status == eval::Status::Certified) out[open[k]] = said[k];
>     }
>   }
>   use_.asking += since(start);
> }
>
> void FormulaEvaluator::range(std::span<const Box3> boxes, std::span<eval::Range> out) const {
>   reference_->range(boxes, out);
> }
>
> GpuUse FormulaEvaluator::use() const {
>   const std::lock_guard<std::mutex> lock(mutex_);
>   return use_;
> }
>
> }  // namespace fg::api
> ```
<!-- context:end -->

## Connections
- [[dot-create()_1]] - `contains` [EXTRACTED]
- [[dot-eval()]] - `contains` [EXTRACTED]
- [[dot-load()_1]] - `contains` [EXTRACTED]
- [[dot-range()]] - `contains` [EXTRACTED]
- [[Clock_3]] - `contains` [EXTRACTED]
- [[FormulaEvaluatoruse()]] - `contains` [EXTRACTED]
- [[algorithm]] - `imports` [EXTRACTED]
- [[chrono]] - `imports` [EXTRACTED]
- [[cmath]] - `imports` [EXTRACTED]
- [[formula_evaluator.h]] - `imports` [EXTRACTED]
- [[since()_1]] - `contains` [EXTRACTED]
- [[utility]] - `imports` [EXTRACTED]
- [[vector_129]] - `imports` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_294
---
source_file: "src/api/gpu_evaluator.cpp"
type: "code"
community: "Community 124"
location: "L1"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_124
---

# gpu_evaluator.cpp

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

File [src/api/gpu_evaluator.cpp](vscode://file/C:/Users/3agamawy/fieldgeom/src/api/gpu_evaluator.cpp) · 215 lines

Recent commits:

- 2026-12-07 · `890eb22b3` · A design is answered by its formula first, and its table is made when needed
- 2026-12-07 · `eea70728e` · Boundary: the faces, edges and corners of a designed part
- 2026-12-07 · `5f9bd6a38` · GPU answers state the full allowance for a file's gaps
- 2026-12-07 · `2f4425a7a` · Engine: the GPU answers where an error is allowed, and draws the surface

Opening comment:

```cpp
// Sign convention: NEGATIVE inside (union = min). Units: millimetres.
```

> [!abstract]- Full source (215 lines)
> ```cpp
> // Sign convention: NEGATIVE inside (union = min). Units: millimetres.
> #include "gpu_evaluator.h"
>
> #include "formula_evaluator.h"
>
> #include <algorithm>
> #include <chrono>
> #include <cmath>
> #include <new>
> #include <utility>
> #include <vector>
>
> #include "fieldgeom/brep/brick_tree.h"
> #include "fieldgeom/brep/bricks.h"
> #include "fieldgeom/brep/face_set.h"
> #include "fieldgeom/gpu/brick_engine.h"
>
> namespace fg::api {
> namespace {
>
> using Clock = std::chrono::steady_clock;
>
> // The card goes through the places one by one, at every point.
> constexpr std::size_t kMostPlaces = 4096;
> // Bricks for all the solids together. A cell with its list takes about 600 bytes, so this is a
> // third of a gigabyte. Past it the bricks are coarser, and more points go to the reference.
> constexpr std::size_t kMostCells = 500'000;
>
> // The leaf's own frame in the world. False: it is scaled.
> bool frame_of(const compile::Placement& place, Frame3& out) {
>   out = {};
>   if (place.identity) return true;
>   if (std::fabs(place.stretch.mid() - 1.0) > 1e-9) return false;
>   const IAffine& a = place.to_local;
>   const auto row = [&a](int i) { return Vec3{a.m[i][0].mid(), a.m[i][1].mid(), a.m[i][2].mid()}; };
>   out.x = row(0);
>   out.y = row(1);
>   out.z = row(2);
>   const Vec3 c{a.c.x.mid(), a.c.y.mid(), a.c.z.mid()};
>   out.origin = -(c.x * out.x + c.y * out.y + c.z * out.z);
>   return true;
> }
>
> }  // namespace
>
> struct GpuEvaluator::Impl {
>   std::shared_ptr<const compile::Program> program;
>   std::unique_ptr<eval::Evaluator> reference;
>   std::unique_ptr<gpu::BrickEngine> card;
>   std::vector<std::uint32_t> leaf;  // of each place
>   double slack = 0.0;               // what the gaps of the files add to every bound
>   mutable std::mutex mutex;
>   mutable GpuUse use;
> };
>
> GpuEvaluator::GpuEvaluator() : impl_(std::make_unique<Impl>()) {}
> GpuEvaluator::~GpuEvaluator() = default;
>
> std::shared_ptr<GpuEvaluator> GpuEvaluator::create(std::shared_ptr<const compile::Program> program,
>                                                    unsigned threads, std::string& why) {
>   if (gpu::devices() == 0) {
>     why = "there is no graphics card to use";
>     return nullptr;
>   }
>   const Clock::time_point start = Clock::now();
>   std::vector<gpu::Place> places;
>   for (const compile::Instr& i : program->tape) {
>     if (i.op != compile::Op::Leaf && i.op != compile::Op::Min) {
>       why = "the field is more than solids in their places";
>       return nullptr;
>     }
>   }
>   if (program->leaves.empty() || program->leaves.size() > kMostPlaces) {
>     why = program->leaves.empty() ? "there is no solid" : "there are too many placed solids";
>     return nullptr;
>   }
>   std::shared_ptr<GpuEvaluator> out(new GpuEvaluator());
>   for (std::uint32_t i = 0; i < program->leaves.size(); ++i) {
>     const compile::Leaf& leaf = program->leaves[i];
>     gpu::Place place;
>     if (leaf.kind != compile::LeafKind::FaceSet || !frame_of(leaf.place, place.at)) {
>       why = "the field is more than solids in their places";
>       return nullptr;
>     }
>     place.solid = leaf.resource;
>     place.box = program->face_sets[leaf.resource]->info().bounds;
>     places.push_back(place);
>     out->impl_->leaf.push_back(i);
>   }
>   // Around several solids there are points that are near to none of them.
>   brep::BrickOptions options = places.size() > 1 ? brep::motion_options() : brep::BrickOptions{};
>   options.threads = threads;
>   options.cells =
>       static_cast<std::uint32_t>(kMostCells / std::max<std::size_t>(1, program->face_sets.size()));
>   std::vector<std::shared_ptr<gpu::BrickEngine>> solids;
>   for (const std::shared_ptr<const brep::FaceSet>& set : program->face_sets) {
>     const std::shared_ptr<const brep::brick::Tables> tables = brep::brick_tables(*set, options);
>     if (tables == nullptr) {
>       why = "a solid is not closed, or has a face without a box";
>       return nullptr;
>     }
>     double seconds = 0.0;
>     solids.push_back(gpu::BrickEngine::build(*tables, seconds, why));
>     if (solids.back() == nullptr) return nullptr;
>     // The allowance the bricks were proven with, which is also the reference's: about twice the
>     // largest gap of the file. One gap alone would state too little.
>     out->impl_->slack = std::max(out->impl_->slack, tables->plan.slack);
>   }
>   out->impl_->card = gpu::BrickEngine::join(std::move(solids), places, why);
>   if (out->impl_->card == nullptr) return nullptr;
>   out->impl_->reference = eval::make_reference_evaluator(program, threads);
>   out->impl_->program = std::move(program);
>   out->impl_->use.used = true;
>   out->impl_->use.device = out->impl_->card->device();
>   out->impl_->use.preparing = std::chrono::duration<double>(Clock::now() - start).count();
>   return out;
> }
>
> void GpuEvaluator::eval(std::span<const Vec3> points, const eval::EvalOptions& options,
>                         std::span<eval::Sample> out) const {
>   const std::lock_guard<std::mutex> lock(impl_->mutex);
>   const std::size_t n = std::min(points.size(), out.size());
>   if (n == 0) return;
>   std::vector<brep::brick::Answer> answers(n);
>   gpu::BrickTimes times;
>   std::string why;
>   if (!(options.within_mm > 0.0) || !impl_->card->evaluate(points.first(n), answers, times, why)) {
>     std::fill(answers.begin(), answers.end(), brep::brick::Answer{});
>     if (!why.empty()) impl_->use.why = why;  // the reference answers them all
>   }
>   std::vector<std::size_t> left;
>   for (std::size_t i = 0; i < n; ++i) {
>     const brep::brick::Answer& a = answers[i];
>     // What the caller allows is on top of the gaps of the file, which the reference's own bound
>     // holds too (mark 41 of specs/STEP4.md). The bound that is stated holds both.
>     const double bound = static_cast<double>(a.bound) + impl_->slack;
>     if (a.state != brep::brick::kCertified || static_cast<double>(a.bound) > options.within_mm) {
>       left.push_back(i);
>       continue;
>     }
>     const compile::FaceFrom face =
>         compile::named(impl_->program->leaves[impl_->leaf[a.solid]], a.face);
>     eval::Sample& s = out[i];
>     s.value = a.value;
>     s.error_bound = bound;
>     s.gradient = options.gradient ? Vec3{a.gx, a.gy, a.gz} : Vec3{};
>     s.patch = {face.source.v, face.face, face.instance};
>     s.status = eval::Status::Certified;
>   }
>   impl_->use.points += n;
>   impl_->use.left += left.size();
>   if (left.empty()) return;
>   const Clock::time_point start = Clock::now();
>   std::vector<Vec3> ask(left.size());
>   std::vector<eval::Sample> said(left.size());
>   for (std::size_t k = 0; k < left.size(); ++k) ask[k] = points[left[k]];
>   impl_->reference->eval(ask, options, said);
>   for (std::size_t k = 0; k < left.size(); ++k) out[left[k]] = said[k];
>   impl_->use.asking += std::chrono::duration<double>(Clock::now() - start).count();
> }
>
> void GpuEvaluator::range(std::span<const Box3> boxes, std::span<eval::Range> out) const {
>   impl_->reference->range(boxes, out);
> }
>
> std::size_t GpuEvaluator::batch() const { return std::size_t{1} << 18; }
>
> GpuUse GpuEvaluator::use() const {
>   const std::lock_guard<std::mutex> lock(impl_->mutex);
>   return impl_->use;
> }
>
> std::shared_ptr<GpuEvaluator> DesignBricks::get(std::string& why) {
>   const std::lock_guard<std::mutex> lock(mutex_);
>   if (!tried_) {
>     tried_ = true;
>     try {
>       made_ = GpuEvaluator::create(scene_->field(), threads_, why_);
>     } catch (const std::bad_alloc&) {
>       why_ = "there is not enough memory for it";  // the reference needs far less
>     }
>   }
>   if (made_ == nullptr) why = why_;
>   return made_;
> }
> std::shared_ptr<GpuEvaluator> DesignBricks::made() const {
>   const std::lock_guard<std::mutex> lock(mutex_);
>   return made_;
> }
>
> std::shared_ptr<CardEvaluator> GpuKeeper::get(const std::shared_ptr<const Scene>& scene, Way way,
>                                               unsigned threads, std::string& why) {
>   const std::lock_guard<std::mutex> lock(mutex_);
>   if (program_ != scene->program) {
>     kept_ = {};  // the room on the card first
>     bricks_ = std::make_shared<DesignBricks>(scene, threads);
>     program_ = scene->program;
>   }
>   const bool design = scene->faces != nullptr;
>   Kept& k = kept_[static_cast<std::size_t>(design ? way : Way::Faces)];
>   if (!k.tried) {
>     k.tried = true;
>     if (design && way != Way::Faces) {
>       k.evaluator = FormulaEvaluator::create(scene, way == Way::Exact ? bricks_ : nullptr, threads,
>                                              card_, k.why);
>     }
>     if (k.evaluator == nullptr && (!design || way != Way::Formula)) {
>       k.evaluator = bricks_->get(k.why);
>     }
>   }
>   why = k.evaluator != nullptr ? "" : k.why;
>   return k.evaluator;
> }
>
> }  // namespace fg::api
> ```
<!-- context:end -->

## Connections
- [[dot-create()_2]] - `contains` [EXTRACTED]
- [[dot-eval()_1]] - `contains` [EXTRACTED]
- [[dot-get()_1]] - `contains` [EXTRACTED]
- [[dot-get()_3]] - `contains` [EXTRACTED]
- [[dot-made()]] - `contains` [EXTRACTED]
- [[dot-range()_1]] - `contains` [EXTRACTED]
- [[Clock_1]] - `contains` [EXTRACTED]
- [[GpuEvaluatorGpuEvaluator()]] - `contains` [EXTRACTED]
- [[GpuEvaluatorbatch()]] - `contains` [EXTRACTED]
- [[GpuEvaluatoruse()]] - `contains` [EXTRACTED]
- [[algorithm]] - `imports` [EXTRACTED]
- [[brick_engine.h]] - `imports` [EXTRACTED]
- [[brick_tree.h]] - `imports` [EXTRACTED]
- [[bricks.h]] - `imports` [EXTRACTED]
- [[chrono]] - `imports` [EXTRACTED]
- [[cmath]] - `imports` [EXTRACTED]
- [[face_set.h]] - `imports` [EXTRACTED]
- [[formula_evaluator.h]] - `imports` [EXTRACTED]
- [[frame_of()_1]] - `contains` [EXTRACTED]
- [[gpu_evaluator.h]] - `imports` [EXTRACTED]
- [[impl_]] - `contains` [EXTRACTED]
- [[new]] - `imports` [EXTRACTED]
- [[utility]] - `imports` [EXTRACTED]
- [[vector_98]] - `imports` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_124
---
source_file: "src/api/gpu_evaluator.cpp"
type: "code"
community: "Community 337"
location: "L1"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_337
---

# gpu_evaluator.cpp

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

File [src/api/gpu_evaluator.cpp](vscode://file/C:/Users/3agamawy/fieldgeom/src/api/gpu_evaluator.cpp) · 443 lines

Recent commits:

- 2026-12-09 · `05d848b8b` · Count the points the card leaves to the processor by reason
- 2026-12-09 · `4d1b40515` · Bound each answer by the gaps of the faces near it (viewer fixes, item 5)
- 2026-12-09 · `a59d23999` · Take the bricks to the GPU a part of space at a time
- 2026-12-08 · `0b23567a3` · Simulations as a job of the engine and from Python, and a quicker table
- 2026-12-07 · `890eb22b3` · A design is answered by its formula first, and its table is made when needed
- 2026-12-07 · `eea70728e` · Boundary: the faces, edges and corners of a designed part
- 2026-12-07 · `5f9bd6a38` · GPU answers state the full allowance for a file's gaps
- 2026-12-07 · `2f4425a7a` · Engine: the GPU answers where an error is allowed, and draws the surface

Opening comment:

```cpp
// Sign convention: NEGATIVE inside (union = min). Units: millimetres.
```

> [!abstract]- Full source (443 lines)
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
> #include "simulator.h"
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
> }  // namespace
>
> struct GpuEvaluator::Impl {
>   std::shared_ptr<const compile::Program> program;
>   std::unique_ptr<eval::Evaluator> reference;
>   mutable std::unique_ptr<gpu::BrickEngine> card;
>   std::vector<std::uint32_t> leaf;  // of each place
>   double slack = 0.0;               // what the gaps of the files add to any bound: the largest
>   // One solid: what its gaps add at each place instead (docs/specs/P2.md, section 14). Null with
>   // several, which may be near each other's gaps.
>   std::shared_ptr<const brep::FaceSet> alone;
>   Frame3 alone_at;
>   mutable std::mutex mutex;
>   mutable GpuUse use;
>   // When the card cannot hold the bricks of the one solid at once (plans/VIEWER_FIXES.md, item 4):
>   // the whole of them here, and the parts of space that go to the card one after the other.
>   std::shared_ptr<const brep::Bricks> whole;
>   int level = 0;
>   std::size_t parts = 0;
>   mutable std::size_t shown = 0;  // the part on the card. `parts`: none
>   std::size_t limit = gpu::kNoLimit;
>   unsigned threads = 1;
> };
>
> namespace {
>
> // What the card may take: what was given, or what it has free less a margin for everything else.
> std::size_t room_on_card(std::uint64_t given) {
>   if (given != 0) {
>     return static_cast<std::size_t>(given);
>   }
>   const std::size_t free = gpu::free_memory(0);
>   constexpr std::size_t kMargin = std::size_t{256} << 20;
>   return free > 2 * kMargin ? free - std::max(kMargin, free / 10) : free / 2;
> }
>
> // The bytes the tables of the bricks take on the card, at most.
> std::size_t table_bytes(const brep::brick::Tables& t) {
>   return sizeof(brep::brick::FaceT<double>) * t.faces.size() +
>          sizeof(brep::brick::CurveT<double>) * t.curves.size() +
>          sizeof(brep::brick::UseT<double>) * t.uses.size() + 4 * t.face_at.size() +
>          sizeof(brep::brick::Piece) * t.pieces.size() +
>          sizeof(brep::brick::PieceNode) * t.piece_tree.size() +
>          sizeof(brep::brick::TrimSide) * t.trim_sides.size() +
>          sizeof(brep::brick::TrimNode) * t.trim_nodes.size() + sizeof(brep::brick::Fine) +
>          (std::size_t{64} << 10);
> }
>
> // In an answer that asks the reference, besides the bricks' own reasons: its part of space did not
> // go to the card.
> constexpr std::uint32_t kNotThere = brep::brick::kWhys;
>
> // Why the card left an answer to the processor.
> void count_left(GpuUse::LeftBy& by, const brep::brick::Answer& a) {
>   namespace brick = brep::brick;
>   if (a.state == brick::kCertified) {
>     ++by.wide;
>     return;
>   }
>   if (a.state == brick::kUnknown) {
>     ++by.unknown;
>     return;
>   }
>   switch (a.face) {
>     case brick::kOutsideCube:
>       ++by.outside;
>       break;
>     case brick::kNoList:
>       ++by.no_list;
>       break;
>     case brick::kNothing:
>       ++by.nothing;
>       break;
>     case brick::kDarkNear:
>       ++by.dark;
>       break;
>     case brick::kBoxNear:
>       ++by.box;
>       break;
>     case brick::kTrimUnsure:
>       ++by.trim;
>       break;
>     case brick::kNoSide:
>       ++by.side;
>       break;
>     default:
>       ++by.failed;
>       break;  // kNotThere
>   }
> }
>
> }  // namespace
>
> GpuEvaluator::GpuEvaluator() : impl_(std::make_unique<Impl>()) {}
> GpuEvaluator::~GpuEvaluator() = default;
>
> // The bricks of one solid where it was read, built here and taken to the card a part of space at a
> // time. A part answers its points with the bits the whole would give, and the whole answers here
> // what a part leaves (brep::split_bricks()), so nothing depends on the parts.
> std::shared_ptr<GpuEvaluator> GpuEvaluator::in_parts(
>     std::shared_ptr<const compile::Program> program, const brep::BrickOptions& options,
>     std::size_t limit, std::string& why) {
>   const auto whole = brep::build_bricks(program->face_sets[0], options);
>   if (whole == nullptr || whole->tables == nullptr) {
>     why = "a solid is not closed, or has a face without a box";
>     return nullptr;
>   }
>   // The smallest number of parts whose largest fits beside the tables, with room for the points.
>   // Twice over: the card's memory is taken in pieces of whole powers of two.
>   const std::size_t tables = table_bytes(*whole->tables);
>   const std::size_t points = std::max<std::size_t>(std::size_t{1} << 20, limit / 8);
>   int level = 0;
>   std::size_t largest = 0;
>   std::size_t all = 0;
>   for (int l = 1; l <= std::min(4, whole->shape.grid_level) && level == 0; ++l) {
>     const std::vector<std::size_t> bytes = brep::part_bytes(*whole, l);
>     if (bytes.empty()) {
>       why = "the bricks could not be cut into parts of space";
>       return nullptr;
>     }
>     largest = *std::max_element(bytes.begin(), bytes.end());
>     if (2 * (tables + largest) + points <= limit) {
>       level = l;
>       for (const std::size_t b : bytes) all += b;
>     }
>   }
>   if (level == 0) {
>     why = "not even a part of the bricks fits in the memory of the graphics card";
>     return nullptr;
>   }
>   std::shared_ptr<GpuEvaluator> out(new GpuEvaluator());
>   Impl& o = *out->impl_;
>   o.card = gpu::BrickEngine::create(brep::part_bricks(*whole, level, 0), why, 0, limit);
>   if (o.card == nullptr) {
>     return nullptr;
>   }
>   o.whole = whole;
>   o.level = level;
>   o.parts = std::size_t{1} << (3 * level);
>   o.shown = 0;
>   o.limit = limit;
>   o.use.groups = static_cast<std::uint32_t>(o.parts);
>   o.use.memory = tables + all;
>   return out;
> }
>
> std::shared_ptr<GpuEvaluator> GpuEvaluator::create(std::shared_ptr<const compile::Program> program,
>                                                    unsigned threads, std::string& why,
>                                                    std::uint64_t memory) {
>   if (gpu::devices() == 0) {
>     why = "there is no graphics card to use";
>     return nullptr;
>   }
>   const Clock::time_point start = Clock::now();
>   const std::size_t limit = room_on_card(memory);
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
>   // One solid where it was read can go to the card a part of space at a time.
>   const bool one = program->face_sets.size() == 1 && places.size() == 1 && places[0].at == Frame3{};
>   std::vector<std::shared_ptr<gpu::BrickEngine>> solids;
>   std::uint64_t held = 0;
>   for (const std::shared_ptr<const brep::FaceSet>& set : program->face_sets) {
>     const std::shared_ptr<const brep::brick::Tables> tables = brep::brick_tables(*set, options);
>     if (tables == nullptr) {
>       why = "a solid is not closed, or has a face without a box";
>       return nullptr;
>     }
>     // The allowance the bricks were proven with, which is also the reference's: about twice the
>     // largest gap of the file. One gap alone would state too little.
>     out->impl_->slack = std::max(out->impl_->slack, tables->plan.slack);
>     double seconds = 0.0;
>     solids.push_back(gpu::BrickEngine::build(*tables, seconds, why, 0, limit));
>     if (solids.back() == nullptr && one && gpu::short_of_memory(why)) {
>       const std::string first = why;
>       const double slack = out->impl_->slack;
>       out = in_parts(program, options, limit, why);
>       if (out == nullptr) {
>         why = first + "; " + why;
>         return nullptr;
>       }
>       out->impl_->slack = slack;
>       out->impl_->leaf.push_back(0);
>       break;
>     }
>     if (solids.back() == nullptr) return nullptr;
>     held += solids.back()->bytes();
>   }
>   if (out->impl_->whole == nullptr) {
>     out->impl_->card = gpu::BrickEngine::join(std::move(solids), places, why);
>     if (out->impl_->card == nullptr) return nullptr;
>     out->impl_->use.groups = 1;
>     out->impl_->use.memory = held;
>   }
>   out->impl_->threads = std::max(1U, threads);
>   if (places.size() == 1) {
>     out->impl_->alone = program->face_sets[places[0].solid];
>     out->impl_->alone_at = places[0].at;
>   }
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
>   std::string why;
>   std::uint64_t* all_left = nullptr;  // one reason for every point
>   if (!(options.within_mm > 0.0)) {
>     all_left = &impl_->use.left_by.exact;  // the reference answers them all
>   } else if (impl_->whole != nullptr) {
>     by_parts(points.first(n), answers);
>   } else if (gpu::BrickTimes times; !impl_->card->evaluate(points.first(n), answers, times, why)) {
>     std::fill(answers.begin(), answers.end(), brep::brick::Answer{});
>     all_left = &impl_->use.left_by.failed;
>     if (!why.empty()) impl_->use.why = why;  // the reference answers them all
>   }
>   // What the caller allows is on top of the gaps of the file, which the reference's own bound
>   // holds too (mark 41 of specs/STEP4.md). The bound that is stated holds both: of one solid,
>   // the gaps that can matter at the point; of several, the largest of them all.
>   const auto good = [&](const brep::brick::Answer& a) {
>     return a.state == brep::brick::kCertified && static_cast<double>(a.bound) <= options.within_mm;
>   };
>   const auto gaps = [&](std::size_t i, const brep::brick::Answer& a) {
>     if (impl_->alone == nullptr) return impl_->slack;
>     // No nearer than the reference's own upper end, which is within its rounding of the truth.
>     const double upper = std::fabs(static_cast<double>(a.value)) + static_cast<double>(a.bound) +
>                          1e-6 * (1.0 + std::fabs(static_cast<double>(a.value)));
>     return impl_->alone->gaps_near(to_local(impl_->alone_at, points[i]), upper);
>   };
>   const auto take = [&](std::size_t i, const brep::brick::Answer& a) {
>     const compile::FaceFrom face =
>         compile::named(impl_->program->leaves[impl_->leaf[a.solid]], a.face);
>     eval::Sample& s = out[i];
>     s.value = a.value;
>     s.error_bound = static_cast<double>(a.bound) + gaps(i, a);
>     s.gradient = options.gradient ? Vec3{a.gx, a.gy, a.gz} : Vec3{};
>     s.patch = {face.source.v, face.face, face.instance};
>     s.status = eval::Status::Certified;
>   };
>   std::vector<std::size_t> left;
>   for (std::size_t i = 0; i < n; ++i) {
>     if (all_left == nullptr && good(answers[i])) {
>       take(i, answers[i]);
>     } else {
>       left.push_back(i);
>       if (all_left == nullptr) count_left(impl_->use.left_by, answers[i]);
>     }
>   }
>   if (all_left != nullptr) *all_left += left.size();
>   impl_->use.points += n;
>   impl_->use.left += left.size();
>   if (left.empty()) return;
>   if (impl_->whole != nullptr && options.within_mm > 0.0) {
>     // What a part left, the whole bricks answer here with the bits the card would have given.
>     std::vector<Vec3> ask(left.size());
>     std::vector<brep::brick::Answer> said(left.size());
>     for (std::size_t k = 0; k < left.size(); ++k) ask[k] = points[left[k]];
>     brep::evaluate(*impl_->whole, ask, said, impl_->threads);
>     std::size_t still = 0;
>     for (std::size_t k = 0; k < left.size(); ++k) {
>       if (good(said[k])) {
>         take(left[k], said[k]);
>       } else {
>         left[still++] = left[k];
>       }
>     }
>     left.resize(still);
>     if (left.empty()) return;
>   }
>   const Clock::time_point start = Clock::now();
>   std::vector<Vec3> ask(left.size());
>   std::vector<eval::Sample> said(left.size());
>   for (std::size_t k = 0; k < left.size(); ++k) ask[k] = points[left[k]];
>   impl_->reference->eval(ask, options, said);
>   for (std::size_t k = 0; k < left.size(); ++k) out[left[k]] = said[k];
>   impl_->use.asking += std::chrono::duration<double>(Clock::now() - start).count();
> }
>
> // The points of each part through the card, the part on the card first. A part that does not go
> // there, or fails there, leaves its points as they are: the whole answers them.
> void GpuEvaluator::by_parts(std::span<const Vec3> points,
>                             std::span<brep::brick::Answer> out) const {
>   Impl& o = *impl_;
>   std::vector<std::vector<std::size_t>> of(o.parts);
>   for (std::size_t i = 0; i < points.size(); ++i) {
>     const std::int64_t k = brep::part_of(*o.whole, o.level, points[i]);
>     if (k >= 0) of[static_cast<std::size_t>(k)].push_back(i);
>   }
>   std::vector<Vec3> ask;
>   std::vector<brep::brick::Answer> said;
>   const auto not_there = [&](std::size_t k) {
>     for (const std::size_t i : of[k]) out[i].face = kNotThere;
>   };
>   for (std::size_t step = 0; step < o.parts; ++step) {
>     const std::size_t k = (o.shown < o.parts ? o.shown + step : step) % o.parts;
>     if (of[k].empty()) continue;
>     std::string why;
>     const brep::Bricks part =
>         k != o.shown ? brep::part_bricks(*o.whole, o.level, k) : brep::Bricks{};
>     if (k != o.shown && o.card != nullptr && !o.card->swap(part, why)) {
>       o.card = nullptr;  // what failed on it stays failed
>     }
>     if (o.card == nullptr) {
>       o.card = gpu::BrickEngine::create(part, why, 0, o.limit);
>     }
>     o.shown = o.card != nullptr ? k : o.parts;
>     if (o.card == nullptr) {
>       o.use.why = why;
>       not_there(k);
>       continue;
>     }
>     ask.resize(of[k].size());
>     said.assign(of[k].size(), brep::brick::Answer{});
>     for (std::size_t j = 0; j < of[k].size(); ++j) ask[j] = points[of[k][j]];
>     gpu::BrickTimes times;
>     if (!o.card->evaluate(ask, said, times, why)) {
>       o.use.why = why;
>       o.card = nullptr;
>       o.shown = o.parts;
>       not_there(k);
>       continue;
>     }
>     for (std::size_t j = 0; j < of[k].size(); ++j) out[of[k][j]] = said[j];
>   }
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
>       made_ = GpuEvaluator::create(scene_->field(), threads_, why_, memory_);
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
>     bricks_ = std::make_shared<DesignBricks>(scene, threads, memory_);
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
- [[dot-by_parts()]] - `contains` [EXTRACTED]
- [[dot-create()_2]] - `contains` [EXTRACTED]
- [[dot-eval()_1]] - `contains` [EXTRACTED]
- [[dot-get()_1]] - `contains` [EXTRACTED]
- [[dot-get()_3]] - `contains` [EXTRACTED]
- [[dot-in_parts()]] - `contains` [EXTRACTED]
- [[dot-made()]] - `contains` [EXTRACTED]
- [[dot-range()_1]] - `contains` [EXTRACTED]
- [[Clock_2]] - `contains` [EXTRACTED]
- [[GpuEvaluatorGpuEvaluator()]] - `contains` [EXTRACTED]
- [[GpuEvaluatorbatch()]] - `contains` [EXTRACTED]
- [[GpuEvaluatoruse()]] - `contains` [EXTRACTED]
- [[algorithm]] - `imports` [EXTRACTED]
- [[brick_engine.h]] - `imports` [EXTRACTED]
- [[brick_tree.h]] - `imports` [EXTRACTED]
- [[bricks.h]] - `imports` [EXTRACTED]
- [[chrono]] - `imports` [EXTRACTED]
- [[cmath]] - `imports` [EXTRACTED]
- [[count_left()]] - `contains` [EXTRACTED]
- [[face_set.h]] - `imports` [EXTRACTED]
- [[formula_evaluator.h]] - `imports` [EXTRACTED]
- [[gpu_evaluator.h]] - `imports` [EXTRACTED]
- [[impl__1]] - `contains` [EXTRACTED]
- [[new]] - `imports` [EXTRACTED]
- [[room_on_card()]] - `contains` [EXTRACTED]
- [[simulator.h]] - `imports` [EXTRACTED]
- [[table_bytes()]] - `contains` [EXTRACTED]
- [[utility]] - `imports` [EXTRACTED]
- [[vector_123]] - `imports` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_337
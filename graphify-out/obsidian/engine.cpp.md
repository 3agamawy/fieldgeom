---
source_file: "src/api/engine.cpp"
type: "code"
community: "Community 88"
location: "L1"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_88
---

# engine.cpp

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

File [src/api/engine.cpp](vscode://file/C:/Users/3agamawy/fieldgeom/src/api/engine.cpp) · 899 lines

Recent commits:

- 2026-12-11 · `e7fd5d6b8` · Phase 1.5: three surface paths, scan read-outs, curvature, making checks, round features and their edits
- 2026-12-10 · `885821cf0` · bricks: a point the placed solids do not settle together is not called outside
- 2026-12-09 · `20a7aac99` · Engine, fg and the service take --overlap-check all|freeform
- 2026-12-09 · `56949f3df` · engine, service, page: open files share the memory for bricks, and say how much
- 2026-12-09 · `c1bba184b` · Count the points the card leaves to the processor by reason
- 2026-12-09 · `2d14c9c46` · Drawing: time each step, an honest bar, a picture on the way
- 2026-12-09 · `7a4fac69d` · Take the bricks to the GPU a part of space at a time
- 2026-12-09 · `f310b7de0` · Say on the page what the GPU did, and why not
- 2026-12-08 · `0b23567a3` · Simulations as a job of the engine and from Python, and a quicker table
- 2026-12-07 · `890eb22b3` · A design is answered by its formula first, and its table is made when needed
- and 6 earlier

> [!abstract]- Full source (899 lines)
> ```cpp
> #include "fieldgeom/api/engine.h"
>
> #include <algorithm>
> #include <atomic>
> #include <cctype>
> #include <chrono>
> #include <exception>
> #include <mutex>
> #include <thread>
> #include <utility>
>
> #include "fieldgeom/compile/formula.h"
> #include "fieldgeom/core/job.h"
> #include "fieldgeom/graph/shape.h"
> #include "fieldgeom/step/reader.h"
> #include "gpu_evaluator.h"
> #include "simulator.h"
>
> namespace fg::api {
>
> const char* to_string(JobState s) noexcept {
>   switch (s) {
>     case JobState::Queued:
>       return "queued";
>     case JobState::Running:
>       return "running";
>     case JobState::Succeeded:
>       return "succeeded";
>     case JobState::Failed:
>       return "failed";
>     case JobState::Cancelled:
>       return "cancelled";
>   }
>   return "unknown";
> }
>
> namespace {
>
> template <class Step>
> GpuUse::LeftBy& each(GpuUse::LeftBy& a, const GpuUse::LeftBy& b, Step step) {
>   for (auto field : {&GpuUse::LeftBy::exact, &GpuUse::LeftBy::failed, &GpuUse::LeftBy::outside,
>                      &GpuUse::LeftBy::no_list, &GpuUse::LeftBy::nothing, &GpuUse::LeftBy::dark,
>                      &GpuUse::LeftBy::unknown, &GpuUse::LeftBy::box, &GpuUse::LeftBy::trim,
>                      &GpuUse::LeftBy::side, &GpuUse::LeftBy::together, &GpuUse::LeftBy::wide}) {
>     a.*field = step(a.*field, b.*field);
>   }
>   return a;
> }
>
> }  // namespace
>
> GpuUse::LeftBy& GpuUse::LeftBy::operator+=(const LeftBy& other) {
>   return each(*this, other, [](std::uint64_t x, std::uint64_t y) { return x + y; });
> }
> GpuUse::LeftBy& GpuUse::LeftBy::operator-=(const LeftBy& other) {
>   return each(*this, other, [](std::uint64_t x, std::uint64_t y) { return x - y; });
> }
>
> namespace {
>
> // One step of a job that has several: its progress is a share of the whole.
> class Share final : public JobContext {
>  public:
>   Share(JobContext& whole, double from, double to) : whole_(whole), from_(from), to_(to) {}
>   void report(std::string_view stage, double fraction) override {
>     whole_.report(stage, from_ + (to_ - from_) * std::clamp(fraction, 0.0, 1.0));
>   }
>   bool cancelled() const override { return whole_.cancelled(); }
>
>  private:
>   JobContext& whole_;
>   double from_;
>   double to_;
> };
>
> }  // namespace
>
> namespace {
>
> // The processor's answers for a design whose faces are known. Where the formula is sure of its
> // distance, that is the answer: it is quick and has the least rounding. The faces answer the rest.
> class DesignEvaluator final : public eval::Evaluator {
>  public:
>   // `boxes`: range() is about the faces, for a program that is made of them.
>   DesignEvaluator(const Scene& scene, bool boxes, unsigned threads)
>       : formula_(eval::make_reference_evaluator(scene.program, threads)),
>         design_(scene.faces),
>         boxes_(boxes),
>         threads_(threads) {}
>
>   void eval(std::span<const Vec3> points, const eval::EvalOptions& options,
>             std::span<eval::Sample> out) const override {
>     formula_->eval(points, options, out);
>     std::vector<std::size_t> open;
>     std::vector<Vec3> at;
>     for (std::size_t k = 0; k < points.size(); ++k) {
>       if (out[k].status == eval::Status::Certified) continue;
>       open.push_back(k);
>       at.push_back(points[k]);
>     }
>     if (open.empty() || !known()) return;
>     std::vector<eval::Sample> answers(open.size());
>     faces_->eval(at, options, answers);
>     for (std::size_t k = 0; k < open.size(); ++k) {
>       if (answers[k].status == eval::Status::Certified) out[open[k]] = answers[k];
>     }
>   }
>   void range(std::span<const Box3> boxes, std::span<eval::Range> out) const override {
>     (boxes_ && design_->whole() && known() ? faces_ : formula_)->range(boxes, out);
>   }
>
>  private:
>   // Works out the faces when they are needed for the first time.
>   bool known() const {
>     const std::lock_guard<std::mutex> lock(mutex_);
>     if (faces_ == nullptr && design_->get() != nullptr) {
>       faces_ = eval::make_reference_evaluator(design_->get(), threads_);
>     }
>     return faces_ != nullptr;
>   }
>   std::shared_ptr<eval::Evaluator> formula_;
>   std::shared_ptr<const DesignFaces> design_;
>   bool boxes_;
>   unsigned threads_;
>   mutable std::mutex mutex_;
>   mutable std::shared_ptr<eval::Evaluator> faces_;
> };
>
> // A picture asks every shape of a design about every box.
> constexpr std::size_t kMostSimple = 32;
>
> // Why a job has no keeper.
> constexpr const char* kNoCard = "the engine was started without the graphics card";
> constexpr const char* kExact = "exact answers were asked for, which only the processor gives";
>
> // The evaluator for a job: on the graphics card if there is a keeper and the field can go there.
> // Without a keeper, `without` says why.
> struct Chosen {
>   std::shared_ptr<eval::Evaluator> evaluator;
>   std::shared_ptr<CardEvaluator> card;
>   GpuUse before;
>
>   Chosen(GpuKeeper* keeper, const char* without, const std::shared_ptr<const Scene>& scene, Way way,
>          unsigned threads, GpuUse& use) {
>     if (keeper != nullptr) {
>       card = keeper->get(scene, way, threads, use);
>     } else {
>       use.why = without;
>     }
>     if (card != nullptr) {
>       before = card->use();
>       evaluator = card;
>     } else if (way != Way::Formula && scene->faces != nullptr) {
>       evaluator = std::make_shared<DesignEvaluator>(*scene, way == Way::Faces, threads);
>     } else {
>       evaluator = eval::make_reference_evaluator(scene->program, threads);
>     }
>   }
>   // What was used since.
>   void report(GpuUse& use) const {
>     if (card == nullptr) return;
>     use = card->use();
>     use.preparing = before.points == 0 ? use.preparing : 0.0;
>     use.points -= before.points;
>     use.left -= before.left;
>     use.left_by -= before.left_by;
>     use.asking -= before.asking;
>   }
> };
>
> }  // namespace
>
> Engine::Engine(const EngineConfig& config)
>     : config_(config),
>       keeper_(config.gpu ? std::make_shared<GpuKeeper>(config.gpu_memory) : nullptr),
>       simulator_(std::make_shared<Simulator>(config.gpu)) {}
>
> // What every job has: its progress, its cancel flag, its failure and its thread.
> struct Job::Core : JobContext {
>   // What the running work sees.
>   void report(std::string_view stage, double fraction) override {
>     const std::lock_guard<std::mutex> lock(mutex);
>     progress.stage = stage;
>     progress.fraction = std::clamp(fraction, 0.0, 1.0);
>   }
>   bool cancelled() const override { return cancel.load(std::memory_order_relaxed); }
>
>   void finish(JobState state) {
>     const std::lock_guard<std::mutex> lock(mutex);
>     progress.state = state;
>     progress.stage = state == JobState::Succeeded ? "done" : to_string(state);
>     if (state == JobState::Succeeded) progress.fraction = 1.0;
>   }
>   // For a job that has failed before it started, so that the caller has one way to learn of
>   // every failure.
>   void fail(std::string why) {
>     failure = std::move(why);
>     finish(JobState::Failed);
>   }
>
>   // Runs `work` on the job's own thread. It says how the job ended, and what it throws fails
>   // the job and nothing else.
>   template <typename Work>
>   void start(const char* what, Work work) {
>     thread = std::thread([this, what, work = std::move(work)]() mutable {
>       {
>         const std::lock_guard<std::mutex> lock(mutex);
>         progress.state = JobState::Running;
>       }
>       JobState end = JobState::Cancelled;
>       try {
>         if (!cancelled()) end = work();
>       } catch (const std::exception& e) {
>         failure = std::string("the ") + what + " stopped: " + e.what();
>         end = JobState::Failed;
>       }
>       finish(end);
>     });
>   }
>
>   // Reads `from` with the importer that knows it. Only a finished import is handed out.
>   JobState read(JobContext& context, const ImporterRegistry& importers, io::ByteSource* from,
>                 const io::ImportOptions& options, io::ImportResult& out) {
>     if (from == nullptr) {
>       failure = "there is nothing to read";
>       return JobState::Failed;
>     }
>     const io::Importer* importer = importers.find(*from);
>     if (importer == nullptr) {
>       failure = "no importer recognizes \"" + from->name() + "\"";
>       return JobState::Failed;
>     }
>     io::ImportResult result = importer->import(*from, options, context);
>     if (result.cancelled || cancelled()) return JobState::Cancelled;
>     out = std::move(result);
>     return JobState::Succeeded;
>   }
>
>   mutable std::mutex mutex;
>   JobProgress progress;
>   std::atomic<bool> cancel{false};
>   std::string failure;
>   std::thread thread;
> };
>
> Job::Job(std::unique_ptr<Core> core) : core_(std::move(core)) {}
>
> Job::~Job() {
>   cancel();
>   wait();
> }
>
> JobProgress Job::progress() const {
>   const std::lock_guard<std::mutex> lock(core_->mutex);
>   return core_->progress;
> }
>
> void Job::cancel() { core_->cancel.store(true, std::memory_order_relaxed); }
>
> JobState Job::wait() {
>   if (core_->thread.joinable()) core_->thread.join();
>   return progress().state;
> }
>
> const std::string& Job::failure() const { return core_->failure; }
>
> // ------------------------------------------------------------------------------- import
> struct ImportJob::Impl final : Job::Core {
>   std::unique_ptr<io::ByteSource> source;
>   io::ImportResult result;
> };
>
> ImportJob::ImportJob(std::unique_ptr<Impl> impl) : Job(std::move(impl)) {}
>
> const io::ImportResult& ImportJob::result() const {
>   return static_cast<const Impl&>(*core_).result;
> }
>
> // --------------------------------------------------------------------------------- load
> struct LoadJob::Impl final : Job::Core {
>   std::unique_ptr<io::ByteSource> source;
>   std::shared_ptr<const Scene> scene;
> };
>
> LoadJob::LoadJob(std::unique_ptr<Impl> impl) : Job(std::move(impl)) {}
>
> std::shared_ptr<const Scene> LoadJob::scene() const {
>   return static_cast<const Impl&>(*core_).scene;
> }
>
> // ----------------------------------------------------------------------------- evaluate
> struct EvalJob::Impl final : Job::Core {
>   std::shared_ptr<const Scene> scene;
>   std::vector<Vec3> points;
>   eval::EvalOptions options;
>   unsigned threads = 1;
>   std::vector<eval::Sample> samples;
>   std::shared_ptr<GpuKeeper> keeper;
>   GpuUse use;
>
>   JobState run() {
>     if (scene == nullptr) {
>       failure = "there is no scene to evaluate";
>       return JobState::Failed;
>     }
>     if (scene->program == nullptr) {
>       failure = "the scene has no field to evaluate";
>       return JobState::Failed;
>     }
>     // Without a certificate the caller asks for what min and max give by themselves.
>     const Way way = options.certify != eval::Certify::None ? Way::Exact : Way::Formula;
>     const bool quick = options.within_mm > 0.0;
>     const Chosen chosen(quick ? keeper.get() : nullptr, quick ? kNoCard : kExact, scene, way,
>                         threads, use);
>     const eval::Evaluator* evaluator = chosen.evaluator.get();
>     // In pieces, so that the job can be cancelled and can say how far it is.
>     const std::size_t piece =
>         chosen.card != nullptr ? std::size_t{1} << 21 : std::size_t{1024} * threads;
>     std::vector<eval::Sample> out(points.size());
>     for (std::size_t at = 0; at < points.size(); at += piece) {
>       if (cancelled()) return JobState::Cancelled;
>       const std::size_t n = std::min(piece, points.size() - at);
>       evaluator->eval(std::span<const Vec3>(points).subspan(at, n), options,
>                       std::span<eval::Sample>(out).subspan(at, n));
>       report("evaluating", static_cast<double>(at + n) / static_cast<double>(points.size()));
>     }
>     chosen.report(use);
>     samples = std::move(out);
>     return JobState::Succeeded;
>   }
> };
>
> EvalJob::EvalJob(std::unique_ptr<Impl> impl) : Job(std::move(impl)) {}
>
> std::span<const eval::Sample> EvalJob::samples() const {
>   return static_cast<const Impl&>(*core_).samples;
> }
> const GpuUse& EvalJob::gpu() const { return static_cast<const Impl&>(*core_).use; }
>
> // ------------------------------------------------------------------------------ surface
> struct SurfaceJob::Impl final : Job::Core {
>   std::shared_ptr<const Scene> scene;
>   mesh::SurfaceOptions options;
>   unsigned threads = 1;
>   mesh::Surface surface;
>   std::shared_ptr<GpuKeeper> keeper;
>   GpuUse use;
>   mutable std::mutex picture_mutex;
>   std::shared_ptr<const mesh::Surface> picture;
>   std::uint64_t pictures = 0;
>
>   JobState run() {
>     if (scene == nullptr || scene->program == nullptr) {
>       failure = scene == nullptr ? "there is no scene to draw" : "the scene has no field to draw";
>       return JobState::Failed;
>     }
>     if (scene->faces == nullptr || simple(*scene->program)) {
>       draw(Way::Formula, *scene->program);
>       const bool good = surface.suspect == 0 && surface.open == 0 && !surface.triangles.empty();
>       if (cancelled() || good || scene->field() == scene->program) return end();
>     }
>     draw(Way::Faces, *scene->field());
>     return end();
>   }
>
>  private:
>   // Pieces that run into each other, like the walls and corners of a rounded pocket, have seams
>   // that the faces do not have, and the picture from the formula is slow there.
>   static bool simple(const compile::Program& design) {
>     compile::Formula formula;
>     std::string why;
>     return design.leaves.size() <= kMostSimple && compile::make_formula(design, formula, why) &&
>            formula.plates.empty();
>   }
>   void draw(Way way, const compile::Program& program) {
>     const Chosen chosen(keeper.get(), kNoCard, scene, way, threads, use);
>     mesh::SurfaceOptions asked = options;
>     asked.on_round = [this](mesh::Surface s) {
>       auto shown = std::make_shared<const mesh::Surface>(std::move(s));
>       const std::lock_guard<std::mutex> lock(picture_mutex);
>       picture = std::move(shown);
>       ++pictures;
>     };
>     surface = mesh::extract(program, *chosen.evaluator, asked, *this);
>     {
>       // The solid is there: a picture of it on the way is not needed any more.
>       const std::lock_guard<std::mutex> lock(picture_mutex);
>       picture.reset();
>     }
>     chosen.report(use);
>   }
>   JobState end() {
>     if (!cancelled()) return JobState::Succeeded;
>     surface = {};
>     return JobState::Cancelled;
>   }
> };
>
> SurfaceJob::SurfaceJob(std::unique_ptr<Impl> impl) : Job(std::move(impl)) {}
>
> const mesh::Surface& SurfaceJob::surface() const {
>   return static_cast<const Impl&>(*core_).surface;
> }
> const GpuUse& SurfaceJob::gpu() const { return static_cast<const Impl&>(*core_).use; }
> std::shared_ptr<const mesh::Surface> SurfaceJob::picture(std::uint64_t* number) const {
>   const Impl& impl = static_cast<const Impl&>(*core_);
>   const std::lock_guard<std::mutex> lock(impl.picture_mutex);
>   if (number != nullptr) *number = impl.pictures;
>   return impl.picture;
> }
>
> // ----------------------------------------------------------------- the other two paths (#8)
> const char* to_string(SurfacePath p) noexcept {
>   switch (p) {
>     case SurfacePath::Mesh:
>       return "mesh";
>     case SurfacePath::Direct:
>       return "direct";
>     case SurfacePath::Witnesses:
>       return "witnesses";
>   }
>   return "mesh";
> }
>
> bool surface_path(std::string_view text, SurfacePath& out) {
>   for (const SurfacePath p : {SurfacePath::Mesh, SurfacePath::Direct, SurfacePath::Witnesses}) {
>     if (text == to_string(p)) {
>       out = p;
>       return true;
>     }
>   }
>   return false;
> }
>
> namespace {
>
> // What a picture of plan A or plan B asks. As the mesh does: the design's own formula where the
> // design is simple or has no faces of its own, and its faces otherwise, because pieces that run
> // into each other have seams that the faces do not have.
> struct Asked {
>   Way way = Way::Formula;
>   std::shared_ptr<const compile::Program> program;
> };
> Asked asked_of(const Scene& scene) {
>   Asked out;
>   out.program = scene.program;
>   if (scene.faces == nullptr) return out;
>   compile::Formula formula;
>   std::string why;
>   const bool simple = scene.program->leaves.size() <= kMostSimple &&
>                       compile::make_formula(*scene.program, formula, why) && formula.plates.empty();
>   if (simple || scene.field() == scene.program) return out;
>   out.way = Way::Faces;
>   out.program = scene.field();
>   return out;
> }
>
> double seconds_since(std::chrono::steady_clock::time_point start) {
>   return std::chrono::duration<double>(std::chrono::steady_clock::now() - start).count();
> }
>
> }  // namespace
>
> struct DirectJob::Impl final : Job::Core {
>   std::shared_ptr<const Scene> scene;
>   DirectRequest request;
>   unsigned threads = 1;
>   std::shared_ptr<GpuKeeper> keeper;
>   view::DirectView view;
>   std::shared_ptr<const view::Occupancy> occupancy;
>   double seconds_cells = 0.0;
>   double seconds_rays = 0.0;
>   GpuUse use;
>
>   JobState run() {
>     if (scene == nullptr || scene->program == nullptr) {
>       failure = scene == nullptr ? "there is no scene to look at" : "the scene has no field";
>       return JobState::Failed;
>     }
>     if (!view::valid(request.camera)) {
>       failure = "the camera describes no picture";
>       return JobState::Failed;
>     }
>     const Asked asked = asked_of(*scene);
>     const Chosen chosen(keeper.get(), kNoCard, scene, asked.way, threads, use);
>     occupancy = request.occupancy;
>     if (occupancy == nullptr) {
>       const auto start = std::chrono::steady_clock::now();
>       report("coarse cells", 0.0);
>       view::CellOptions coarse;
>       coarse.size = view::cell_size(*asked.program, {}) * 4.0;
>       coarse.within_mm = request.options.within_mm;
>       const view::SurfaceCells cells =
>           view::surface_cells(*asked.program, *chosen.evaluator, coarse, *this);
>       if (cancelled()) return JobState::Cancelled;
>       if (cells.cells.empty()) {
>         failure = cells.note.empty() ? "the field has no surface" : cells.note;
>         return JobState::Failed;
>       }
>       occupancy = std::make_shared<const view::Occupancy>(view::occupancy(cells));
>       seconds_cells = seconds_since(start);
>     }
>     const auto start = std::chrono::steady_clock::now();
>     report("rays", 0.2);
>     view = view::direct_view(*asked.program, *chosen.evaluator, *occupancy, request.camera,
>                              request.options, *this);
>     seconds_rays = seconds_since(start);
>     chosen.report(use);
>     if (!cancelled()) return JobState::Succeeded;
>     view = {};
>     return JobState::Cancelled;
>   }
> };
>
> DirectJob::DirectJob(std::unique_ptr<Impl> impl) : Job(std::move(impl)) {}
> const view::DirectView& DirectJob::view() const { return static_cast<const Impl&>(*core_).view; }
> std::shared_ptr<const view::Occupancy> DirectJob::occupancy() const {
>   return static_cast<const Impl&>(*core_).occupancy;
> }
> double DirectJob::seconds_cells() const { return static_cast<const Impl&>(*core_).seconds_cells; }
> double DirectJob::seconds_rays() const { return static_cast<const Impl&>(*core_).seconds_rays; }
> const GpuUse& DirectJob::gpu() const { return static_cast<const Impl&>(*core_).use; }
>
> struct WitnessJob::Impl final : Job::Core {
>   std::shared_ptr<const Scene> scene;
>   WitnessRequest request;
>   unsigned threads = 1;
>   std::shared_ptr<GpuKeeper> keeper;
>   std::shared_ptr<const view::WitnessCache> cache;
>   view::Refilled refilled;
>   std::vector<Box3> dirty;
>   double seconds = 0.0;
>   GpuUse use;
>
>   JobState run() {
>     if (scene == nullptr || scene->program == nullptr) {
>       failure = scene == nullptr ? "there is no scene to look at" : "the scene has no field";
>       return JobState::Failed;
>     }
>     const auto start = std::chrono::steady_clock::now();
>     const Asked asked = asked_of(*scene);
>     const Chosen chosen(keeper.get(), kNoCard, scene, asked.way, threads, use);
>     view::WitnessOptions options = request.options;
>     const bool refill = request.from != nullptr && request.before != nullptr &&
>                         request.before->program != nullptr && !request.from->points.empty();
>     if (refill) {
>       // Where the two designs differ, with room for the cells that touch the change.
>       auto next = std::make_shared<view::WitnessCache>(*request.from);
>       options.levels = next->cells.levels;
>       options.spacing = next->cells.size;
>       options.tolerance = next->tolerance;
>       dirty = view::dirty_boxes(*request.before->program, *scene->program,
>                                 2.0 * next->cells.half_diagonal());
>       refilled = view::refill(*next, *asked.program, *chosen.evaluator, dirty, options, *this);
>       if (cancelled()) return JobState::Cancelled;
>       if (refilled.done) cache = std::move(next);
>     }
>     if (cache == nullptr) {
>       refilled = {};
>       auto made = std::make_shared<view::WitnessCache>(
>           view::witnesses(*asked.program, *chosen.evaluator, options, *this));
>       if (cancelled()) return JobState::Cancelled;
>       cache = std::move(made);
>     }
>     seconds = seconds_since(start);
>     chosen.report(use);
>     return JobState::Succeeded;
>   }
> };
>
> WitnessJob::WitnessJob(std::unique_ptr<Impl> impl) : Job(std::move(impl)) {}
> std::shared_ptr<const view::WitnessCache> WitnessJob::cache() const {
>   return static_cast<const Impl&>(*core_).cache;
> }
> const view::Refilled& WitnessJob::refilled() const {
>   return static_cast<const Impl&>(*core_).refilled;
> }
> std::span<const Box3> WitnessJob::dirty() const { return static_cast<const Impl&>(*core_).dirty; }
> double WitnessJob::seconds() const { return static_cast<const Impl&>(*core_).seconds; }
> const GpuUse& WitnessJob::gpu() const { return static_cast<const Impl&>(*core_).use; }
>
> // ------------------------------------------------------------------- the checks (#9, #11)
> struct ScanJob::Impl final : Job::Core {
>   std::shared_ptr<const Scene> scene;
>   ScanRequest request;
>   unsigned threads = 1;
>   std::shared_ptr<GpuKeeper> keeper;
>   std::vector<eval::Sample> samples;
>   ScanReport result;
>   std::shared_ptr<const view::WitnessCache> points;
>   GpuUse use;
>
>   JobState run() {
>     if (scene == nullptr || scene->program == nullptr) {
>       failure = scene == nullptr ? "there is no scene to compare with" : "the scene has no field";
>       return JobState::Failed;
>     }
>     if (request.mesh.points.empty()) {
>       failure = "the scan holds no point";
>       return JobState::Failed;
>     }
>     // The deviations, as an evaluation gives them.
>     {
>       const eval::EvalOptions& options = request.options;
>       const Way way = options.certify != eval::Certify::None ? Way::Exact : Way::Formula;
>       const bool quick = options.within_mm > 0.0;
>       const Chosen chosen(quick ? keeper.get() : nullptr, quick ? kNoCard : kExact, scene, way,
>                           threads, use);
>       const std::vector<Vec3>& at = request.mesh.points;
>       const std::size_t piece =
>           chosen.card != nullptr ? std::size_t{1} << 21 : std::size_t{1024} * threads;
>       std::vector<eval::Sample> out(at.size());
>       for (std::size_t from = 0; from < at.size(); from += piece) {
>         if (cancelled()) return JobState::Cancelled;
>         const std::size_t n = std::min(piece, at.size() - from);
>         chosen.evaluator->eval(std::span<const Vec3>(at).subspan(from, n), options,
>                                std::span<eval::Sample>(out).subspan(from, n));
>         report("deviations", 0.7 * static_cast<double>(from + n) / static_cast<double>(at.size()));
>       }
>       chosen.report(use);
>       samples = std::move(out);
>     }
>     // The other way round: points of the part, and whether the scan shows them.
>     points = request.points;
>     if (points == nullptr) {
>       report("points of the part", 0.7);
>       const std::unique_ptr<eval::Evaluator> reference =
>           eval::make_reference_evaluator(scene->program, threads);
>       view::WitnessOptions how;
>       how.spacing = request.report.spacing;
>       how.pieces = false;  // the points are counted by face, not drawn
>       auto made = std::make_shared<view::WitnessCache>(
>           view::witnesses(*scene->program, *reference, how, *this));
>       if (cancelled()) return JobState::Cancelled;
>       points = std::move(made);
>     }
>     report("coverage", 0.9);
>     result = scan_report(samples, request.mesh, *points, request.report);
>     return cancelled() ? JobState::Cancelled : JobState::Succeeded;
>   }
> };
>
> ScanJob::ScanJob(std::unique_ptr<Impl> impl) : Job(std::move(impl)) {}
> std::span<const eval::Sample> ScanJob::samples() const {
>   return static_cast<const Impl&>(*core_).samples;
> }
> const ScanReport& ScanJob::report() const { return static_cast<const Impl&>(*core_).result; }
> const io::TriangleMesh& ScanJob::mesh() const {
>   return static_cast<const Impl&>(*core_).request.mesh;
> }
> std::shared_ptr<const view::WitnessCache> ScanJob::points() const {
>   return static_cast<const Impl&>(*core_).points;
> }
> const GpuUse& ScanJob::gpu() const { return static_cast<const Impl&>(*core_).use; }
>
> struct DfmJob::Impl final : Job::Core {
>   std::shared_ptr<const Scene> scene;
>   DfmRequest request;
>   unsigned threads = 1;
>   DfmReport result;
>
>   JobState run() {
>     if (scene == nullptr) {
>       failure = "there is no scene to ask";
>       return JobState::Failed;
>     }
>     result = api::dfm(*scene, request, threads, *this);
>     if (!cancelled()) return JobState::Succeeded;
>     result = {};
>     return JobState::Cancelled;
>   }
> };
>
> DfmJob::DfmJob(std::unique_ptr<Impl> impl) : Job(std::move(impl)) {}
> const DfmReport& DfmJob::report() const { return static_cast<const Impl&>(*core_).result; }
>
> // ----------------------------------------------------------------------------- simulate
> struct SimulateJob::Impl final : Job::Core {
>   Simulation simulation;
>   SimulationResult result;
>   unsigned threads = 1;
>   std::shared_ptr<Simulator> simulator;
>
>   JobState run() {
>     SimulationResult out;
>     if (!simulator->run(simulation, threads, *this, out, failure)) {
>       return failure.empty() ? JobState::Cancelled : JobState::Failed;
>     }
>     result = std::move(out);
>     return JobState::Succeeded;
>   }
> };
>
> SimulateJob::SimulateJob(std::unique_ptr<Impl> impl) : Job(std::move(impl)) {}
>
> const SimulationResult& SimulateJob::result() const {
>   return static_cast<const Impl&>(*core_).result;
> }
>
> // ---------------------------------------------------------------------------- importers
> void ImporterRegistry::add(std::unique_ptr<io::Importer> importer) {
>   if (importer) importers_.push_back(std::move(importer));
> }
>
> std::vector<io::ImporterInfo> ImporterRegistry::list() const {
>   std::vector<io::ImporterInfo> out;
>   for (const auto& i : importers_) out.push_back(i->info());
>   return out;
> }
>
> const io::Importer* ImporterRegistry::find(io::ByteSource& source) const {
>   for (const auto& i : importers_) {
>     if (i->probe(source).recognized) return i.get();
>   }
>   const std::string name = source.name();
>   const std::size_t dot = name.rfind('.');
>   if (dot == std::string::npos) return nullptr;
>   std::string extension = name.substr(dot + 1);
>   for (char& c : extension) c = static_cast<char>(std::tolower(static_cast<unsigned char>(c)));
>   for (const auto& i : importers_) {
>     const std::vector<std::string> known = i->info().extensions;
>     if (std::find(known.begin(), known.end(), extension) != known.end()) return i.get();
>   }
>   return nullptr;
> }
>
> // ------------------------------------------------------------------------------- engine
> std::unique_ptr<Engine> Engine::create(const EngineConfig& config) {
>   std::unique_ptr<Engine> engine(new Engine(config));
>   engine->config_.threads = std::max(1U, config.threads);
>   engine->importers_.add(step::make_importer());
>   return engine;
> }
>
> std::unique_ptr<ImportJob> Engine::import(std::unique_ptr<io::ByteSource> source,
>                                           const io::ImportOptions& options) {
>   auto impl = std::make_unique<ImportJob::Impl>();
>   ImportJob::Impl* job = impl.get();
>   job->source = std::move(source);
>   const ImporterRegistry* importers = &importers_;
>   job->start("import", [job, importers, options] {
>     return job->read(*job, *importers, job->source.get(), options, job->result);
>   });
>   return std::unique_ptr<ImportJob>(new ImportJob(std::move(impl)));
> }
>
> std::unique_ptr<ImportJob> Engine::import_file(const std::string& path,
>                                                const io::ImportOptions& options) {
>   auto file = std::make_unique<io::FileSource>(path);
>   if (!file->ok()) {
>     auto impl = std::make_unique<ImportJob::Impl>();
>     impl->fail("cannot open \"" + path + "\"");
>     return std::unique_ptr<ImportJob>(new ImportJob(std::move(impl)));
>   }
>   return import(std::move(file), options);
> }
>
> std::unique_ptr<LoadJob> Engine::load(std::unique_ptr<io::ByteSource> source,
>                                       const io::ImportOptions& options) {
>   auto impl = std::make_unique<LoadJob::Impl>();
>   LoadJob::Impl* job = impl.get();
>   job->source = std::move(source);
>   const ImporterRegistry* importers = &importers_;
>   brep::FaceSetOptions solids;
>   solids.overlap = config_.overlap_check;
>   job->start("load", [job, importers, options, solids, threads = std::max(1U, config_.threads)] {
>     // A shape file is the engine's own format, not an import: it is read here.
>     if (io::ByteSource* from = job->source.get(); from != nullptr) {
>       char head[64] = {};
>       const std::size_t n = from->read_at(0, head);
>       if (graph::looks_like_shape(std::string_view(head, n))) {
>         std::string text(static_cast<std::size_t>(from->size()), '\0');
>         text.resize(from->read_at(0, text));
>         std::shared_ptr<const Scene> scene = shape_scene(text, from->name(), *job, threads);
>         if (scene == nullptr || job->cancelled()) return JobState::Cancelled;
>         job->scene = std::move(scene);
>         return JobState::Succeeded;
>       }
>     }
>     // Reading is the smaller share of the work, preparing the solids the larger.
>     Share reading(*job, 0.0, 0.4);
>     io::ImportResult result;
>     const JobState read = job->read(reading, *importers, job->source.get(), options, result);
>     if (read != JobState::Succeeded) return read;
>     Share building(*job, 0.4, 1.0);
>     std::shared_ptr<const Scene> scene = build_scene(std::move(result), building, solids);
>     if (scene == nullptr || job->cancelled()) return JobState::Cancelled;
>     job->scene = std::move(scene);  // only a finished scene is published
>     return JobState::Succeeded;
>   });
>   return std::unique_ptr<LoadJob>(new LoadJob(std::move(impl)));
> }
>
> std::unique_ptr<LoadJob> Engine::load_file(const std::string& path,
>                                            const io::ImportOptions& options) {
>   auto file = std::make_unique<io::FileSource>(path);
>   if (!file->ok()) {
>     auto impl = std::make_unique<LoadJob::Impl>();
>     impl->fail("cannot open \"" + path + "\"");
>     return std::unique_ptr<LoadJob>(new LoadJob(std::move(impl)));
>   }
>   return load(std::move(file), options);
> }
>
> std::unique_ptr<EvalJob> Engine::evaluate(std::shared_ptr<const Scene> scene,
>                                           std::vector<Vec3> points,
>                                           const eval::EvalOptions& options) {
>   auto impl = std::make_unique<EvalJob::Impl>();
>   EvalJob::Impl* job = impl.get();
>   job->scene = std::move(scene);
>   job->points = std::move(points);
>   job->options = options;
>   job->threads = config_.threads;
>   job->keeper = keeper_;
>   job->start("evaluation", [job] { return job->run(); });
>   return std::unique_ptr<EvalJob>(new EvalJob(std::move(impl)));
> }
>
> std::unique_ptr<SurfaceJob> Engine::surface(std::shared_ptr<const Scene> scene,
>                                             const mesh::SurfaceOptions& options) {
>   auto impl = std::make_unique<SurfaceJob::Impl>();
>   SurfaceJob::Impl* job = impl.get();
>   job->scene = std::move(scene);
>   job->options = options;
>   job->threads = config_.threads;
>   job->keeper = keeper_;
>   job->start("surface", [job] { return job->run(); });
>   return std::unique_ptr<SurfaceJob>(new SurfaceJob(std::move(impl)));
> }
>
> std::unique_ptr<DirectJob> Engine::view_direct(std::shared_ptr<const Scene> scene,
>                                                DirectRequest request) {
>   auto impl = std::make_unique<DirectJob::Impl>();
>   DirectJob::Impl* job = impl.get();
>   job->scene = std::move(scene);
>   job->request = std::move(request);
>   job->threads = config_.threads;
>   job->keeper = keeper_;
>   job->start("direct view", [job] { return job->run(); });
>   return std::unique_ptr<DirectJob>(new DirectJob(std::move(impl)));
> }
>
> std::unique_ptr<WitnessJob> Engine::witnesses(std::shared_ptr<const Scene> scene,
>                                               WitnessRequest request) {
>   auto impl = std::make_unique<WitnessJob::Impl>();
>   WitnessJob::Impl* job = impl.get();
>   job->scene = std::move(scene);
>   job->request = std::move(request);
>   job->threads = config_.threads;
>   job->keeper = keeper_;
>   job->start("witness cache", [job] { return job->run(); });
>   return std::unique_ptr<WitnessJob>(new WitnessJob(std::move(impl)));
> }
>
> std::unique_ptr<ScanJob> Engine::scan(std::shared_ptr<const Scene> scene, ScanRequest request) {
>   auto impl = std::make_unique<ScanJob::Impl>();
>   ScanJob::Impl* job = impl.get();
>   job->scene = std::move(scene);
>   job->request = std::move(request);
>   job->threads = config_.threads;
>   job->keeper = keeper_;
>   job->start("comparison with the scan", [job] { return job->run(); });
>   return std::unique_ptr<ScanJob>(new ScanJob(std::move(impl)));
> }
>
> std::unique_ptr<DfmJob> Engine::dfm(std::shared_ptr<const Scene> scene, DfmRequest request) {
>   auto impl = std::make_unique<DfmJob::Impl>();
>   DfmJob::Impl* job = impl.get();
>   job->scene = std::move(scene);
>   job->request = std::move(request);
>   job->threads = config_.threads;
>   job->start("check", [job] { return job->run(); });
>   return std::unique_ptr<DfmJob>(new DfmJob(std::move(impl)));
> }
>
> MemoryUse Engine::memory() const {
>   if (keeper_ == nullptr) {
>     MemoryUse none;
>     none.from = kNoCard;
>     return none;
>   }
>   return keeper_->memory();
> }
>
> void Engine::forget(const std::shared_ptr<const Scene>& scene) {
>   if (keeper_ != nullptr && scene != nullptr) keeper_->forget(scene->program.get());
> }
>
> std::unique_ptr<SimulateJob> Engine::simulate(Simulation simulation) {
>   auto impl = std::make_unique<SimulateJob::Impl>();
>   SimulateJob::Impl* job = impl.get();
>   job->simulation = std::move(simulation);
>   job->threads = std::max(1U, config_.threads);
>   job->simulator = simulator_;
>   job->start("simulation", [job] { return job->run(); });
>   return std::unique_ptr<SimulateJob>(new SimulateJob(std::move(impl)));
> }
>
> }  // namespace fg::api
> ```
<!-- context:end -->

## Connections
- [[Asked]] - `contains` [EXTRACTED]
- [[Chosen]] - `contains` [EXTRACTED]
- [[DesignEvaluator]] - `contains` [EXTRACTED]
- [[DfmJobDfmJob()]] - `contains` [EXTRACTED]
- [[DfmJobImpl]] - `contains` [EXTRACTED]
- [[DfmJobreport()]] - `contains` [EXTRACTED]
- [[DirectJobDirectJob()]] - `contains` [EXTRACTED]
- [[DirectJobImpl]] - `contains` [EXTRACTED]
- [[DirectJobgpu()]] - `contains` [EXTRACTED]
- [[DirectJoboccupancy()]] - `contains` [EXTRACTED]
- [[DirectJobseconds_cells()]] - `contains` [EXTRACTED]
- [[DirectJobseconds_rays()]] - `contains` [EXTRACTED]
- [[DirectJobview()]] - `contains` [EXTRACTED]
- [[EngineEngine()]] - `contains` [EXTRACTED]
- [[Enginecreate()]] - `contains` [EXTRACTED]
- [[Enginedfm()]] - `contains` [EXTRACTED]
- [[Engineevaluate()]] - `contains` [EXTRACTED]
- [[Engineforget()]] - `contains` [EXTRACTED]
- [[Engineimport()]] - `contains` [EXTRACTED]
- [[Engineimport_file()]] - `contains` [EXTRACTED]
- [[Engineload()]] - `contains` [EXTRACTED]
- [[Engineload_file()]] - `contains` [EXTRACTED]
- [[Enginememory()]] - `contains` [EXTRACTED]
- [[Enginescan()]] - `contains` [EXTRACTED]
- [[Enginesimulate()]] - `contains` [EXTRACTED]
- [[Enginesurface()]] - `contains` [EXTRACTED]
- [[Engineview_direct()]] - `contains` [EXTRACTED]
- [[Enginewitnesses()]] - `contains` [EXTRACTED]
- [[EvalJobEvalJob()]] - `contains` [EXTRACTED]
- [[EvalJobImpl]] - `contains` [EXTRACTED]
- [[EvalJobgpu()]] - `contains` [EXTRACTED]
- [[EvalJobsamples()]] - `contains` [EXTRACTED]
- [[Formula_2]] - `imports` [EXTRACTED]
- [[GpuUseLeftByoperator+=()]] - `contains` [EXTRACTED]
- [[ImportJobImpl]] - `contains` [EXTRACTED]
- [[ImportJobImportJob()]] - `contains` [EXTRACTED]
- [[ImportJobresult()]] - `contains` [EXTRACTED]
- [[ImporterRegistryadd()]] - `contains` [EXTRACTED]
- [[ImporterRegistryfind()]] - `contains` [EXTRACTED]
- [[ImporterRegistrylist()]] - `contains` [EXTRACTED]
- [[JobCore]] - `contains` [EXTRACTED]
- [[JobJob()]] - `contains` [EXTRACTED]
- [[Jobcancel()]] - `contains` [EXTRACTED]
- [[Jobfailure()]] - `contains` [EXTRACTED]
- [[Jobprogress()]] - `contains` [EXTRACTED]
- [[Jobwait()]] - `contains` [EXTRACTED]
- [[LoadJobImpl]] - `contains` [EXTRACTED]
- [[LoadJobLoadJob()]] - `contains` [EXTRACTED]
- [[LoadJobscene()]] - `contains` [EXTRACTED]
- [[One static library, fieldgeom, with sources grouped by module; the layering test, not separate targets, checks which module may include which]] - `references` [EXTRACTED]
- [[ScanJobImpl]] - `contains` [EXTRACTED]
- [[ScanJobScanJob()]] - `contains` [EXTRACTED]
- [[ScanJobgpu()]] - `contains` [EXTRACTED]
- [[ScanJobmesh()]] - `contains` [EXTRACTED]
- [[ScanJobpoints()]] - `contains` [EXTRACTED]
- [[ScanJobreport()]] - `contains` [EXTRACTED]
- [[ScanJobsamples()]] - `contains` [EXTRACTED]
- [[Share]] - `contains` [EXTRACTED]
- [[SimulateJobImpl]] - `contains` [EXTRACTED]
- [[SimulateJobSimulateJob()]] - `contains` [EXTRACTED]
- [[SimulateJobresult()]] - `contains` [EXTRACTED]
- [[SurfaceJobImpl]] - `contains` [EXTRACTED]
- [[SurfaceJobSurfaceJob()]] - `contains` [EXTRACTED]
- [[SurfaceJobgpu()]] - `contains` [EXTRACTED]
- [[SurfaceJobpicture()]] - `contains` [EXTRACTED]
- [[SurfaceJobsurface()]] - `contains` [EXTRACTED]
- [[WitnessJobImpl]] - `contains` [EXTRACTED]
- [[WitnessJobWitnessJob()]] - `contains` [EXTRACTED]
- [[WitnessJobcache()]] - `contains` [EXTRACTED]
- [[WitnessJobdirty()]] - `contains` [EXTRACTED]
- [[WitnessJobgpu()]] - `contains` [EXTRACTED]
- [[WitnessJobrefilled()]] - `contains` [EXTRACTED]
- [[WitnessJobseconds()]] - `contains` [EXTRACTED]
- [[algorithm]] - `imports` [EXTRACTED]
- [[asked_of()]] - `contains` [EXTRACTED]
- [[atomic_2]] - `imports` [EXTRACTED]
- [[cctype]] - `imports` [EXTRACTED]
- [[chrono]] - `imports` [EXTRACTED]
- [[each()]] - `contains` [EXTRACTED]
- [[engine.h]] - `imports` [EXTRACTED]
- [[exception]] - `imports` [EXTRACTED]
- [[gpu_evaluator.h]] - `imports` [EXTRACTED]
- [[job.h]] - `imports` [EXTRACTED]
- [[mutex_17]] - `imports` [EXTRACTED]
- [[reader.h]] - `imports` [EXTRACTED]
- [[seconds_since()]] - `contains` [EXTRACTED]
- [[shape.h]] - `imports` [EXTRACTED]
- [[simulator.h]] - `imports` [EXTRACTED]
- [[surface_path()]] - `contains` [EXTRACTED]
- [[thread_5]] - `imports` [EXTRACTED]
- [[to_string()_10]] - `contains` [EXTRACTED]
- [[utility]] - `imports` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_88
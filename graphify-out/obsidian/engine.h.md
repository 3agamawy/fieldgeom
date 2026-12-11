---
source_file: "include/fieldgeom/api/engine.h"
type: "code"
community: "Community 294"
location: "L1"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_294
---

# engine.h

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

File [include/fieldgeom/api/engine.h](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/api/engine.h) · 264 lines

Recent commits:

- 2026-12-10 · `885821cf0` · bricks: a point the placed solids do not settle together is not called outside
- 2026-12-09 · `20a7aac99` · Engine, fg and the service take --overlap-check all|freeform
- 2026-12-09 · `f04381115` · engine: a file alone may take three quarters of the memory for bricks
- 2026-12-09 · `56949f3df` · engine, service, page: open files share the memory for bricks, and say how much
- 2026-12-09 · `c1bba184b` · Count the points the card leaves to the processor by reason
- 2026-12-09 · `2d14c9c46` · Drawing: time each step, an honest bar, a picture on the way
- 2026-12-09 · `7a4fac69d` · Take the bricks to the GPU a part of space at a time
- 2026-12-08 · `0b23567a3` · Simulations as a job of the engine and from Python, and a quicker table
- 2026-12-07 · `2f4425a7a` · Engine: the GPU answers where an error is allowed, and draws the surface
- 2026-12-06 · `fb17f2e1c` · mesh: the surface of a field as triangles, checked against the field
- and 2 earlier

Opening comment:

```cpp
// Sign convention: NEGATIVE inside (union = min). Units: millimetres.
//
// The engine facade: the one door every client goes through, the command-line tool and the
// tests included (docs/ARCHITECTURE.md, section 12). It holds the importers and runs the work
// that can take long as jobs that report progress and can be cancelled: reading a model, turning
// it into its field, and evaluating a batch of points. Projects, commands and the other kinds of
// job come with the phases that need them.
//
// An engine has no global state: two engines in one process know nothing of each other. An
// engine must outlive the jobs it started, and importers are added before jobs are started.
```

> [!abstract]- Full source (264 lines)
> ```cpp
> // Sign convention: NEGATIVE inside (union = min). Units: millimetres.
> //
> // The engine facade: the one door every client goes through, the command-line tool and the
> // tests included (docs/ARCHITECTURE.md, section 12). It holds the importers and runs the work
> // that can take long as jobs that report progress and can be cancelled: reading a model, turning
> // it into its field, and evaluating a batch of points. Projects, commands and the other kinds of
> // job come with the phases that need them.
> //
> // An engine has no global state: two engines in one process know nothing of each other. An
> // engine must outlive the jobs it started, and importers are added before jobs are started.
> #pragma once
>
> #include <cstdint>
> #include <memory>
> #include <span>
> #include <string>
> #include <vector>
>
> #include "fieldgeom/api/scene.h"
> #include "fieldgeom/api/simulate.h"
> #include "fieldgeom/core/vec.h"
> #include "fieldgeom/eval/evaluator.h"
> #include "fieldgeom/io/importer.h"
> #include "fieldgeom/io/source.h"
> #include "fieldgeom/mesh/surface.h"
>
> namespace fg::api {
>
> struct GpuKeeper;
> class Simulator;
>
> struct ApiVersion {
>   std::uint16_t major = 0;  // a change here may break clients. 0: nothing is promised yet
>   std::uint16_t minor = 5;
>   std::uint16_t patch = 0;
> };
>
> struct EngineConfig {
>   // Threads a batch of points is split over. No result depends on this number. The memory limit
>   // and the seed arrive with their phases.
>   unsigned threads = 1;
>   // Surfaces are drawn with the graphics card, and it answers points that may be a little off
>   // (EvalOptions::within_mm). Without a card, or for a field it cannot take, the processor does it.
>   bool gpu = false;
>   // The bytes the bricks of all scenes together may take (Engine::memory()). 0: learnt at the
>   // start, the least of what the card has free and what this process may still take (the limit of
>   // the job object it runs in, else the memory that is free), each less a margin. A scene takes at
>   // most what is left less a quarter of the whole, which stays for smaller files, or all that is
>   // left once no more than that quarter is. What does not fit is taken a part of the space at a
>   // time (GpuUse::groups), or left to the processor (GpuUse::needed).
>   std::uint64_t gpu_memory = 0;
>   // Which solids of a loaded file are searched for a surface that passes through itself
>   // (face_set.crossing): every solid, or only those with freeform faces, the way before.
>   brep::OverlapCheck overlap_check = brep::OverlapCheck::All;
> };
>
> // The memory the engine gives to the bricks of the open scenes on the card.
> struct MemoryUse {
>   std::uint64_t allowed = 0;  // bytes, for all scenes together
>   std::uint64_t used = 0;     // what their bricks take now
>   std::string from;           // where `allowed` came from
> };
>
> // What the graphics card did for a job.
> struct GpuUse {
>   bool used = false;
>   std::string why;           // not used, or it failed on the way: why
>   std::string device;        // its name
>   double preparing = 0.0;    // seconds to bring the solids there, when this job had to
>   std::uint64_t points = 0;  // points it was asked about
>   std::uint64_t left = 0;    // those the processor answered, because the card could not
>   // Why, for each of `left` one reason.
>   struct LeftBy {
>     std::uint64_t exact = 0;    // exact answers were asked for, which only the processor gives
>     std::uint64_t failed = 0;   // the card failed, or their part of space could not go there
>     std::uint64_t outside = 0;  // outside the space the bricks cover
>     // Their brick has no list of faces: too many faces are near, or float32 is too coarse there.
>     std::uint64_t no_list = 0;
>     std::uint64_t nothing = 0;  // nothing in their brick's list answers
>     std::uint64_t dark = 0;     // a face that is not evaluated is about as near as the nearest one
>     std::uint64_t unknown = 0;  // a face that is not evaluated may be the nearest
>     // Something float32 cannot answer is near: a piece of a freeform face that is not proven, or
>     // a face known only by its box.
>     std::uint64_t box = 0;
>     // Whether the foot lies inside its face cannot be told, and the face is near: an edge or a
>     // seam is near.
>     std::uint64_t trim = 0;
>     std::uint64_t side = 0;  // the nearest things do not agree on the side
>     // Several placed solids are near, and together they do not settle it.
>     std::uint64_t together = 0;
>     std::uint64_t wide = 0;  // answered, but with a bound wider than was allowed
>     // Reason by reason.
>     LeftBy& operator+=(const LeftBy& other);
>     LeftBy& operator-=(const LeftBy& other);
>   } left_by;
>   double asking = 0.0;  // seconds that took
>   // The parts of space the bricks were cut into, because the card could not hold them all at
>   // once: 1 when it could. They go to the card one after the other.
>   std::uint32_t groups = 0;
>   std::uint64_t memory = 0;  // bytes the bricks and their tables take there, all parts together
>   // Not used because its bricks did not fit in the memory left for them: the bytes they would
>   // need at least. 0 otherwise.
>   std::uint64_t needed = 0;
> };
>
> enum class JobState : std::uint8_t { Queued, Running, Succeeded, Failed, Cancelled };
> const char* to_string(JobState s) noexcept;
>
> struct JobProgress {
>   JobState state = JobState::Queued;
>   std::string stage;      // the current step in a few words
>   double fraction = 0.0;  // the share of the job that is done, from 0 to 1
> };
>
> // A piece of work running on a thread of its own. Destroying the job cancels it and waits. A job
> // that failed or was cancelled publishes nothing: its outputs are empty.
> class Job {
>  public:
>   virtual ~Job();
>   Job(const Job&) = delete;
>   Job& operator=(const Job&) = delete;
>
>   JobProgress progress() const;  // cheap, from any thread, at any time
>   void cancel();                 // cooperative: the work stops at its next check
>   // Waits for the job to end and says how it ended.
>   JobState wait();
>   // After wait() returned Failed: why.
>   const std::string& failure() const;
>
>  protected:
>   struct Core;
>   explicit Job(std::unique_ptr<Core> core);
>   std::unique_ptr<Core> core_;
> };
>
> // Reading a model.
> class ImportJob final : public Job {
>  public:
>   // After wait(): what was read. Empty unless the job succeeded.
>   const io::ImportResult& result() const;
>
>  private:
>   friend class Engine;
>   struct Impl;
>   explicit ImportJob(std::unique_ptr<Impl> impl);
> };
>
> // Reading a model and turning it into its field.
> class LoadJob final : public Job {
>  public:
>   // After wait(): the scene. Null unless the job succeeded. A scene whose file holds nothing
>   // that can be evaluated is still a scene: its diagnostics say why it has no program.
>   std::shared_ptr<const Scene> scene() const;
>
>  private:
>   friend class Engine;
>   struct Impl;
>   explicit LoadJob(std::unique_ptr<Impl> impl);
> };
>
> // Evaluating a batch of points on a scene.
> class EvalJob final : public Job {
>  public:
>   // After wait(): one sample per point, in the order of the points. Empty unless the job
>   // succeeded.
>   std::span<const eval::Sample> samples() const;
>   const GpuUse& gpu() const;  // after wait()
>
>  private:
>   friend class Engine;
>   struct Impl;
>   explicit EvalJob(std::unique_ptr<Impl> impl);
> };
>
> // Drawing the surface of a scene as triangles, for display only.
> class SurfaceJob final : public Job {
>  public:
>   // After wait(): the surface. Empty unless the job succeeded. One without triangles says why.
>   const mesh::Surface& surface() const;
>   const GpuUse& gpu() const;  // after wait()
>   // While it runs: the latest picture of a round (mesh::SurfaceOptions::on_round), to be shown
>   // early. Null before the first and once the drawing is over. `number` counts the pictures so far.
>   std::shared_ptr<const mesh::Surface> picture(std::uint64_t* number = nullptr) const;
>
>  private:
>   friend class Engine;
>   struct Impl;
>   explicit SurfaceJob(std::unique_ptr<Impl> impl);
> };
>
> // Simulated motions around a part and its fixture.
> class SimulateJob final : public Job {
>  public:
>   const SimulationResult& result() const;  // after wait(). Empty unless the job succeeded
>
>  private:
>   friend class Engine;
>   struct Impl;
>   explicit SimulateJob(std::unique_ptr<Impl> impl);
> };
>
> class ImporterRegistry {
>  public:
>   void add(std::unique_ptr<io::Importer> importer);
>   std::vector<io::ImporterInfo> list() const;
>   // The importer for a source: the first that recognizes its content, else the first that
>   // lists the extension of its name. Null when there is none.
>   const io::Importer* find(io::ByteSource& source) const;
>
>  private:
>   std::vector<std::unique_ptr<io::Importer>> importers_;
> };
>
> class Engine {
>  public:
>   // An engine with the importers that are built in: STEP.
>   static std::unique_ptr<Engine> create(const EngineConfig& config = {});
>
>   ApiVersion version() const noexcept { return {}; }
>   ImporterRegistry& importers() noexcept { return importers_; }
>
>   // Starts reading a model and returns at once. The source is read on the job's own thread.
>   std::unique_ptr<ImportJob> import(std::unique_ptr<io::ByteSource> source,
>                                     const io::ImportOptions& options = {});
>   std::unique_ptr<ImportJob> import_file(const std::string& path,
>                                          const io::ImportOptions& options = {});
>
>   // The same, and then the model's field: its solids prepared and its graph compiled.
>   std::unique_ptr<LoadJob> load(std::unique_ptr<io::ByteSource> source,
>                                 const io::ImportOptions& options = {});
>   std::unique_ptr<LoadJob> load_file(const std::string& path,
>                                      const io::ImportOptions& options = {});
>
>   // Starts evaluating the points on the scene's field and returns at once. The answers are those
>   // of the reference evaluator, whatever the number of threads, unless options.within_mm allows
>   // the graphics card.
>   std::unique_ptr<EvalJob> evaluate(std::shared_ptr<const Scene> scene, std::vector<Vec3> points,
>                                     const eval::EvalOptions& options = {});
>
>   // Starts drawing the scene's surface and returns at once. The triangles do not depend on the
>   // number of threads. With the graphics card they can differ, within the same tolerance.
>   std::unique_ptr<SurfaceJob> surface(std::shared_ptr<const Scene> scene,
>                                       const mesh::SurfaceOptions& options = {});
>
>   // Starts scoring simulated motions and returns at once. Jobs of one engine take turns, and what
>   // stands around the part stays ready from one to the next. Processor and graphics card give the
>   // same scores.
>   std::unique_ptr<SimulateJob> simulate(Simulation simulation);
>
>   // The memory for bricks, and what the scenes' bricks take of it now.
>   MemoryUse memory() const;
>   // The scene will not be asked about again: its bricks leave the card, and their memory is free
>   // for others once the jobs that still use them have ended.
>   void forget(const std::shared_ptr<const Scene>& scene);
>
>  private:
>   explicit Engine(const EngineConfig& config);
>   EngineConfig config_;
>   std::shared_ptr<GpuKeeper> keeper_;  // null: no graphics card
>   std::shared_ptr<Simulator> simulator_;
>   ImporterRegistry importers_;
> };
>
> }  // namespace fg::api
> ```
<!-- context:end -->

## Connections
- [[ApiVersion]] - `contains` [EXTRACTED]
- [[Engine_1]] - `contains` [EXTRACTED]
- [[EngineConfig]] - `contains` [EXTRACTED]
- [[EvalJob]] - `contains` [EXTRACTED]
- [[GpuKeeper_1]] - `contains` [EXTRACTED]
- [[GpuUse]] - `contains` [EXTRACTED]
- [[ImportJob]] - `contains` [EXTRACTED]
- [[ImporterRegistry]] - `contains` [EXTRACTED]
- [[Job]] - `contains` [EXTRACTED]
- [[JobProgress]] - `contains` [EXTRACTED]
- [[JobState]] - `contains` [EXTRACTED]
- [[LoadJob]] - `contains` [EXTRACTED]
- [[Memory_5]] - `imports` [EXTRACTED]
- [[MemoryUse]] - `contains` [EXTRACTED]
- [[Module api (fgapi) engine facade, job system, importer and exporter registry]] - `implements` [INFERRED]
- [[SimulateJob]] - `contains` [EXTRACTED]
- [[Simulator_1]] - `contains` [EXTRACTED]
- [[SurfaceJob]] - `contains` [EXTRACTED]
- [[api_test.cpp]] - `imports` [EXTRACTED]
- [[benchmain.cpp]] - `imports` [EXTRACTED]
- [[boundary_test.cpp]] - `imports` [EXTRACTED]
- [[census.cpp]] - `imports` [EXTRACTED]
- [[cli.cpp]] - `imports` [EXTRACTED]
- [[cli_test.cpp]] - `imports` [EXTRACTED]
- [[cstdint]] - `imports` [EXTRACTED]
- [[determinism_test.cpp]] - `imports` [EXTRACTED]
- [[draw_check.cpp]] - `imports` [EXTRACTED]
- [[engine.cpp]] - `imports` [EXTRACTED]
- [[engine_race.cpp]] - `imports` [EXTRACTED]
- [[evaluator.h]] - `imports` [EXTRACTED]
- [[face_work.cpp]] - `imports` [EXTRACTED]
- [[far_from_origin_test.cpp]] - `imports` [EXTRACTED]
- [[feature_test.cpp]] - `imports` [EXTRACTED]
- [[features.cpp]] - `imports` [EXTRACTED]
- [[fgfingerprint.cpp]] - `imports` [EXTRACTED]
- [[fgmodel.h]] - `imports` [EXTRACTED]
- [[field_apart_test.cpp]] - `imports` [EXTRACTED]
- [[freeform_trial.cpp]] - `imports` [EXTRACTED]
- [[freeform_trial.cpp_1]] - `imports` [EXTRACTED]
- [[gpu_evaluator.h]] - `imports` [EXTRACTED]
- [[importer.h]] - `imports` [EXTRACTED]
- [[mesh_test.cpp]] - `imports` [EXTRACTED]
- [[native.cpp]] - `imports` [EXTRACTED]
- [[oracle_test.cpp]] - `imports` [EXTRACTED]
- [[probe.cpp]] - `imports` [EXTRACTED]
- [[ray_test.cpp]] - `imports` [EXTRACTED]
- [[real_files_test.cpp]] - `imports` [EXTRACTED]
- [[scene.h]] - `imports` [EXTRACTED]
- [[seam_free_test.cpp]] - `imports` [EXTRACTED]
- [[service.cpp]] - `imports` [EXTRACTED]
- [[service_test.cpp]] - `imports` [EXTRACTED]
- [[simulate_1]] - `imports` [EXTRACTED]
- [[simulate.cpp]] - `imports` [EXTRACTED]
- [[source.h]] - `imports` [EXTRACTED]
- [[span_37]] - `imports` [EXTRACTED]
- [[speed_check.cpp]] - `imports` [EXTRACTED]
- [[string_122]] - `imports` [EXTRACTED]
- [[surface.h]] - `imports` [EXTRACTED]
- [[surface_golden_test.cpp]] - `imports` [EXTRACTED]
- [[vec.h]] - `imports` [EXTRACTED]
- [[vector_129]] - `imports` [EXTRACTED]
- [[view.h]] - `imports` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_294
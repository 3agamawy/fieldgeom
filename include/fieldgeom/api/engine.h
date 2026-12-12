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
#pragma once

#include <cstdint>
#include <memory>
#include <span>
#include <string>
#include <string_view>
#include <vector>

#include "fieldgeom/api/checks.h"
#include "fieldgeom/api/requirements.h"
#include "fieldgeom/api/scene.h"
#include "fieldgeom/api/simulate.h"
#include "fieldgeom/core/vec.h"
#include "fieldgeom/eval/evaluator.h"
#include "fieldgeom/io/importer.h"
#include "fieldgeom/io/source.h"
#include "fieldgeom/mesh/surface.h"
#include "fieldgeom/view/camera.h"
#include "fieldgeom/view/direct.h"
#include "fieldgeom/view/witness.h"

namespace fg::api {

struct GpuKeeper;
class Simulator;

struct ApiVersion {
  std::uint16_t major = 0;  // a change here may break clients. 0: nothing is promised yet
  std::uint16_t minor = 5;
  std::uint16_t patch = 0;
};

struct EngineConfig {
  // Threads a batch of points is split over. No result depends on this number. The memory limit
  // and the seed arrive with their phases.
  unsigned threads = 1;
  // Surfaces are drawn with the graphics card, and it answers points that may be a little off
  // (EvalOptions::within_mm). Without a card, or for a field it cannot take, the processor does it.
  bool gpu = false;
  // The bytes the bricks of all scenes together may take (Engine::memory()). 0: learnt at the
  // start, the least of what the card has free and what this process may still take (the limit of
  // the job object it runs in, else the memory that is free), each less a margin. A scene takes at
  // most what is left less a quarter of the whole, which stays for smaller files, or all that is
  // left once no more than that quarter is. What does not fit is taken a part of the space at a
  // time (GpuUse::groups), or left to the processor (GpuUse::needed).
  std::uint64_t gpu_memory = 0;
  // Which solids of a loaded file are searched for a surface that passes through itself
  // (face_set.crossing): every solid, or only those with freeform faces, the way before.
  brep::OverlapCheck overlap_check = brep::OverlapCheck::All;
};

// The memory the engine gives to the bricks of the open scenes on the card.
struct MemoryUse {
  std::uint64_t allowed = 0;  // bytes, for all scenes together
  std::uint64_t used = 0;     // what their bricks take now
  std::string from;           // where `allowed` came from
};

// What the graphics card did for a job.
struct GpuUse {
  bool used = false;
  std::string why;           // not used, or it failed on the way: why
  std::string device;        // its name
  double preparing = 0.0;    // seconds to bring the solids there, when this job had to
  std::uint64_t points = 0;  // points it was asked about
  std::uint64_t left = 0;    // those the processor answered, because the card could not
  // Why, for each of `left` one reason.
  struct LeftBy {
    std::uint64_t exact = 0;    // exact answers were asked for, which only the processor gives
    std::uint64_t failed = 0;   // the card failed, or their part of space could not go there
    std::uint64_t outside = 0;  // outside the space the bricks cover
    // Their brick has no list of faces: too many faces are near, or float32 is too coarse there.
    std::uint64_t no_list = 0;
    std::uint64_t nothing = 0;  // nothing in their brick's list answers
    std::uint64_t dark = 0;     // a face that is not evaluated is about as near as the nearest one
    std::uint64_t unknown = 0;  // a face that is not evaluated may be the nearest
    // Something float32 cannot answer is near: a piece of a freeform face that is not proven, or
    // a face known only by its box.
    std::uint64_t box = 0;
    // Whether the foot lies inside its face cannot be told, and the face is near: an edge or a
    // seam is near.
    std::uint64_t trim = 0;
    std::uint64_t side = 0;  // the nearest things do not agree on the side
    // Several placed solids are near, and together they do not settle it.
    std::uint64_t together = 0;
    std::uint64_t wide = 0;  // answered, but with a bound wider than was allowed
    // Reason by reason.
    LeftBy& operator+=(const LeftBy& other);
    LeftBy& operator-=(const LeftBy& other);
  } left_by;
  double asking = 0.0;  // seconds that took
  // The parts of space the bricks were cut into, because the card could not hold them all at
  // once: 1 when it could. They go to the card one after the other.
  std::uint32_t groups = 0;
  std::uint64_t memory = 0;  // bytes the bricks and their tables take there, all parts together
  // Not used because its bricks did not fit in the memory left for them: the bytes they would
  // need at least. 0 otherwise.
  std::uint64_t needed = 0;
};

enum class JobState : std::uint8_t { Queued, Running, Succeeded, Failed, Cancelled };
const char* to_string(JobState s) noexcept;

struct JobProgress {
  JobState state = JobState::Queued;
  std::string stage;      // the current step in a few words
  double fraction = 0.0;  // the share of the job that is done, from 0 to 1
};

// A piece of work running on a thread of its own. Destroying the job cancels it and waits. A job
// that failed or was cancelled publishes nothing: its outputs are empty.
class Job {
 public:
  virtual ~Job();
  Job(const Job&) = delete;
  Job& operator=(const Job&) = delete;

  JobProgress progress() const;  // cheap, from any thread, at any time
  void cancel();                 // cooperative: the work stops at its next check
  // Waits for the job to end and says how it ended.
  JobState wait();
  // After wait() returned Failed: why.
  const std::string& failure() const;

 protected:
  struct Core;
  explicit Job(std::unique_ptr<Core> core);
  std::unique_ptr<Core> core_;
};

// Reading a model.
class ImportJob final : public Job {
 public:
  // After wait(): what was read. Empty unless the job succeeded.
  const io::ImportResult& result() const;

 private:
  friend class Engine;
  struct Impl;
  explicit ImportJob(std::unique_ptr<Impl> impl);
};

// Reading a model and turning it into its field.
class LoadJob final : public Job {
 public:
  // After wait(): the scene. Null unless the job succeeded. A scene whose file holds nothing
  // that can be evaluated is still a scene: its diagnostics say why it has no program.
  std::shared_ptr<const Scene> scene() const;

 private:
  friend class Engine;
  struct Impl;
  explicit LoadJob(std::unique_ptr<Impl> impl);
};

// Evaluating a batch of points on a scene.
class EvalJob final : public Job {
 public:
  // After wait(): one sample per point, in the order of the points. Empty unless the job
  // succeeded.
  std::span<const eval::Sample> samples() const;
  const GpuUse& gpu() const;  // after wait()

 private:
  friend class Engine;
  struct Impl;
  explicit EvalJob(std::unique_ptr<Impl> impl);
};

// Drawing the surface of a scene as triangles, for display only.
class SurfaceJob final : public Job {
 public:
  // After wait(): the surface. Empty unless the job succeeded. One without triangles says why.
  const mesh::Surface& surface() const;
  const GpuUse& gpu() const;  // after wait()
  // While it runs: the latest picture of a round (mesh::SurfaceOptions::on_round), to be shown
  // early. Null before the first and once the drawing is over. `number` counts the pictures so far.
  std::shared_ptr<const mesh::Surface> picture(std::uint64_t* number = nullptr) const;

 private:
  friend class Engine;
  struct Impl;
  explicit SurfaceJob(std::unique_ptr<Impl> impl);
};

// The three ways a surface is formed for the eye (docs/specs/PHASE_1_5.md, #8). They stand side
// by side: none replaces another, and a client chooses one for each picture.
enum class SurfacePath : std::uint8_t {
  Mesh,       // today's: triangles made from the field and checked against it (Engine::surface)
  Direct,     // plan A: the field is asked along the rays of one view (Engine::view_direct)
  Witnesses,  // plan B: points on the surface with their records, kept (Engine::witnesses)
};
const char* to_string(SurfacePath p) noexcept;
// Reads "mesh", "direct" or "witnesses". False for anything else, and `out` is untouched.
bool surface_path(std::string_view text, SurfacePath& out);

// Plan A: one picture from one camera.
struct DirectRequest {
  view::Camera camera;
  view::DirectOptions options;
  // The coarse cells of the same scene, from an earlier picture of it (DirectJob::occupancy):
  // a turn of the camera does not make them again. Null: they are made first.
  std::shared_ptr<const view::Occupancy> occupancy;
};
class DirectJob final : public Job {
 public:
  // After wait(): the picture. Empty unless the job succeeded. One without pixels says why.
  const view::DirectView& view() const;
  // After wait(): the coarse cells that were used, for the next picture of the same scene.
  std::shared_ptr<const view::Occupancy> occupancy() const;
  double seconds_cells() const;  // after wait(): making the coarse cells. 0 when they were given
  double seconds_rays() const;   // after wait(): the rays
  const GpuUse& gpu() const;     // after wait()

 private:
  friend class Engine;
  struct Impl;
  explicit DirectJob(std::unique_ptr<Impl> impl);
};

// Plan B: the cache of points on the surface.
struct WitnessRequest {
  view::WitnessOptions options;
  // A cache of the scene `before`, which differs from this one by an edit. It is filled again
  // only where the two differ (view::dirty_boxes), and nothing else of it is touched. Null: the
  // cache is made from nothing.
  std::shared_ptr<const view::WitnessCache> from;
  std::shared_ptr<const Scene> before;
};
class WitnessJob final : public Job {
 public:
  // After wait(): the cache. Null unless the job succeeded. One without points says why.
  std::shared_ptr<const view::WitnessCache> cache() const;
  // After wait(): what a refill did. done == false: the cache was made from nothing.
  const view::Refilled& refilled() const;
  std::span<const Box3> dirty() const;  // after wait(): where a refill looked
  double seconds() const;               // after wait()
  const GpuUse& gpu() const;            // after wait()

 private:
  friend class Engine;
  struct Impl;
  explicit WitnessJob(std::unique_ptr<Impl> impl);
};

// A scan against the scene (docs/specs/PHASE_1_5.md, #9): the deviation at every point of the
// scan, read out by status, and how much of each face of the part the scan shows.
struct ScanRequest {
  io::TriangleMesh mesh;      // the scan as it is compared. The caller refines it if it wants to
  eval::EvalOptions options;  // within_mm above 0 lets the GPU answer
  ScanOptions report;
  // Points of this scene's surface, when the caller has them (WitnessJob::cache). Null: made.
  std::shared_ptr<const view::WitnessCache> points;
};
class ScanJob final : public Job {
 public:
  std::span<const eval::Sample> samples() const;  // after wait(): one per point of the mesh
  const ScanReport& report() const;               // after wait()
  const io::TriangleMesh& mesh() const;
  std::shared_ptr<const view::WitnessCache> points() const;  // after wait(): the ones used
  const GpuUse& gpu() const;                                 // after wait()

 private:
  friend class Engine;
  struct Impl;
  explicit ScanJob(std::unique_ptr<Impl> impl);
};

// A question about making the part (#11): fieldgeom/api/checks.h.
class DfmJob final : public Job {
 public:
  const DfmReport& report() const;  // after wait(). One without an answer says why in its note

 private:
  friend class Engine;
  struct Impl;
  explicit DfmJob(std::unique_ptr<Impl> impl);
};

// The requirements of a design, answered (#34): fieldgeom/api/requirements.h.
struct RequireRequest {
  Requirements requirements;
  std::vector<NamedBody> others;  // the bodies the requirements name: a fixture, a second part
  // Versions of the design, each other values for some of its named sizes. Empty: the scene as
  // it is.
  std::vector<std::vector<NewSize>> versions;
};
class RequireJob final : public Job {
 public:
  // After wait(). One report for the scene as it is, or one a version, in their order.
  const std::vector<RequirementReport>& reports() const;

 private:
  friend class Engine;
  struct Impl;
  explicit RequireJob(std::unique_ptr<Impl> impl);
};

// Simulated motions around a part and its fixture.
class SimulateJob final : public Job {
 public:
  const SimulationResult& result() const;  // after wait(). Empty unless the job succeeded

 private:
  friend class Engine;
  struct Impl;
  explicit SimulateJob(std::unique_ptr<Impl> impl);
};

class ImporterRegistry {
 public:
  void add(std::unique_ptr<io::Importer> importer);
  std::vector<io::ImporterInfo> list() const;
  // The importer for a source: the first that recognizes its content, else the first that
  // lists the extension of its name. Null when there is none.
  const io::Importer* find(io::ByteSource& source) const;

 private:
  std::vector<std::unique_ptr<io::Importer>> importers_;
};

class Engine {
 public:
  // An engine with the importers that are built in: STEP.
  static std::unique_ptr<Engine> create(const EngineConfig& config = {});

  ApiVersion version() const noexcept { return {}; }
  ImporterRegistry& importers() noexcept { return importers_; }

  // Starts reading a model and returns at once. The source is read on the job's own thread.
  std::unique_ptr<ImportJob> import(std::unique_ptr<io::ByteSource> source,
                                    const io::ImportOptions& options = {});
  std::unique_ptr<ImportJob> import_file(const std::string& path,
                                         const io::ImportOptions& options = {});

  // The same, and then the model's field: its solids prepared and its graph compiled.
  std::unique_ptr<LoadJob> load(std::unique_ptr<io::ByteSource> source,
                                const io::ImportOptions& options = {});
  std::unique_ptr<LoadJob> load_file(const std::string& path,
                                     const io::ImportOptions& options = {});

  // Starts evaluating the points on the scene's field and returns at once. The answers are those
  // of the reference evaluator, whatever the number of threads, unless options.within_mm allows
  // the graphics card.
  std::unique_ptr<EvalJob> evaluate(std::shared_ptr<const Scene> scene, std::vector<Vec3> points,
                                    const eval::EvalOptions& options = {});

  // Starts drawing the scene's surface and returns at once. The triangles do not depend on the
  // number of threads. With the graphics card they can differ, within the same tolerance.
  std::unique_ptr<SurfaceJob> surface(std::shared_ptr<const Scene> scene,
                                      const mesh::SurfaceOptions& options = {});

  // The other two ways to a picture (SurfacePath). Each starts and returns at once, and asks the
  // same field as surface() does, on the GPU when options.within_mm allows it.
  std::unique_ptr<DirectJob> view_direct(std::shared_ptr<const Scene> scene, DirectRequest request);
  std::unique_ptr<WitnessJob> witnesses(std::shared_ptr<const Scene> scene,
                                        WitnessRequest request = {});

  // The checks of fieldgeom/api/checks.h as jobs. Each starts and returns at once.
  std::unique_ptr<ScanJob> scan(std::shared_ptr<const Scene> scene, ScanRequest request);
  std::unique_ptr<DfmJob> dfm(std::shared_ptr<const Scene> scene, DfmRequest request);
  std::unique_ptr<RequireJob> require(std::shared_ptr<const Scene> scene, RequireRequest request);

  // Starts scoring simulated motions and returns at once. Jobs of one engine take turns, and what
  // stands around the part stays ready from one to the next. Processor and graphics card give the
  // same scores.
  std::unique_ptr<SimulateJob> simulate(Simulation simulation);

  // The memory for bricks, and what the scenes' bricks take of it now.
  MemoryUse memory() const;
  // The scene will not be asked about again: its bricks leave the card, and their memory is free
  // for others once the jobs that still use them have ended.
  void forget(const std::shared_ptr<const Scene>& scene);

 private:
  explicit Engine(const EngineConfig& config);
  EngineConfig config_;
  std::shared_ptr<GpuKeeper> keeper_;  // null: no graphics card
  std::shared_ptr<Simulator> simulator_;
  ImporterRegistry importers_;
};

}  // namespace fg::api

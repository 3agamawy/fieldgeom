---
source_file: "bench/surface_paths.cpp"
type: "code"
community: "Community 313"
location: "L340"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_313
---

# Bench

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[surface_paths.cpp]] · [bench/surface_paths.cpp:340](vscode://file/C:/Users/3agamawy/fieldgeom/bench/surface_paths.cpp:340)

```cpp
struct Bench {
  std::unique_ptr<api::Engine> engine;
  unsigned threads = 1;
  std::uint32_t rows = 120;
  bool with_plate = true;
  bool failed = false;

  view::Camera camera(const fg::Box3& box, const Vec3& from) const {
    const Vec3 centre = 0.5 * (box.lo + box.hi);
    const double reach = norm(box.hi - box.lo);
    view::Camera c;
    c.target = centre;
    c.eye = centre + (1.5 * reach / norm(from)) * from;
    c.height = 1.05 * reach;
    if (std::abs(from.x) < 1e-9 && std::abs(from.y) < 1e-9) c.up = {0.0, 1.0, 0.0};
    c.rows = rows;
    c.width = rows * 4 / 3;
    return c;
  }

  struct Mesh {
    std::unique_ptr<api::SurfaceJob> job;
    double seconds = 0.0;
  };
  Mesh mesh(const std::shared_ptr<const api::Scene>& scene, double tolerance) {
    fg::mesh::SurfaceOptions options;
    options.tolerance = tolerance;
    const Clock::time_point start = Clock::now();
    Mesh out;
    out.job = engine->surface(scene, options);
    failed |= out.job->wait() != api::JobState::Succeeded;
    out.seconds = since(start);
    return out;
  }
  struct Direct {
    std::unique_ptr<api::DirectJob> job;
    double seconds = 0.0;
  };
  Direct direct(const std::shared_ptr<const api::Scene>& scene, const view::Camera& c,
                double tolerance, std::shared_ptr<const view::Occupancy> occupancy) {
    api::DirectRequest asked;
    asked.camera = c;
    asked.options.tolerance = tolerance;
    asked.options.within_mm = kAllowance;
    asked.occupancy = std::move(occupancy);
    const Clock::time_point start = Clock::now();
    Direct out;
    out.job = engine->view_direct(scene, std::move(asked));
    failed |= out.job->wait() != api::JobState::Succeeded;
    out.seconds = since(start);
    return out;
  }
  struct Points {
    std::unique_ptr<api::WitnessJob> job;
    double seconds = 0.0;
  };
  Points points(const std::shared_ptr<const api::Scene>& scene, double spacing,
                std::shared_ptr<const view::WitnessCache> from,
                std::shared_ptr<const api::Scene> before) {
    api::WitnessRequest asked;
    asked.options.spacing = spacing;
    asked.options.within_mm = kAllowance;
    asked.from = std::move(from);
    asked.before = std::move(before);
    const Clock::time_point start = Clock::now();
    Points out;
    out.job = engine->witnesses(scene, std::move(asked));
    failed |= out.job->wait() != api::JobState::Succeeded || out.job->cache() == nullptr;
    out.seconds = since(start);
    return out;
  }

  // One camera on one scene: the three pictures against the same rays.
  void compare(const api::Scene& scene, const view::Camera& c, const fg::mesh::Surface& surface,
               const view::DirectView& picture, const view::WitnessCache& cache) {
    const Clock::time_point start = Clock::now();
    const std::vector<fg::query::RayHit> truth = truth_of(*scene.program, c, threads);
    std::printf("    the reference followed its rays in %.1f s\n", since(start));
    std::fflush(stdout);
    std::uint64_t certain = 0;
```
*… 23 more lines: [bench/surface_paths.cpp:340-442](vscode://file/C:/Users/3agamawy/fieldgeom/bench/surface_paths.cpp:340)*
<!-- context:end -->

## Connections
- [[dot-camera()]] - `method` [EXTRACTED]
- [[dot-compare()]] - `method` [EXTRACTED]
- [[dot-memory()_1]] - `method` [EXTRACTED]
- [[Direct]] - `method` [EXTRACTED]
- [[Engine_13]] - `references` [EXTRACTED]
- [[Mesh]] - `method` [EXTRACTED]
- [[Points_1]] - `method` [EXTRACTED]
- [[engine_12]] - `defines` [EXTRACTED]
- [[failed_1]] - `defines` [EXTRACTED]
- [[plate()_1]] - `references` [EXTRACTED]
- [[rows_1]] - `defines` [EXTRACTED]
- [[spring()]] - `references` [EXTRACTED]
- [[surface_paths.cpp]] - `contains` [EXTRACTED]
- [[threads_3]] - `defines` [EXTRACTED]
- [[uint32_t_67]] - `references` [EXTRACTED]
- [[unique_ptr_9]] - `references` [EXTRACTED]
- [[with_plate]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_313
---
source_file: "bench/surface_paths.cpp"
type: "code"
community: "Community 398"
location: "L470"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_398
---

# plate()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[surface_paths.cpp]] · [bench/surface_paths.cpp:470](vscode://file/C:/Users/3agamawy/fieldgeom/bench/surface_paths.cpp:470)

```cpp
void plate(Bench& b) {
  std::printf("PLATE: a hole of 10 mm dragged across the edge of a plate of 60 x 40 x 6\n");
  std::shared_ptr<const api::Scene> first =
      api::shape_scene(kPlate, "plate", fg::null_job_context(), b.threads);
  if (first == nullptr || first->program == nullptr) {
    std::printf("  the plate could not be built\n");
    b.failed = true;
    return;
  }
  const std::shared_ptr<api::Document> doc = api::Document::open(first);
  const fg::Box3 box = first->program->bounds;
  const double tolerance = norm(box.hi - box.lo) / 4000.0;  // the same for the three paths
  const view::Camera c = b.camera(box, {0.3, -0.5, 0.8});
  const double spacing = plane_of(c).pixel;  // a point a pixel
  std::printf("  tolerance %.5f mm for mesh and direct, points %.4f mm apart (a pixel)\n",
              tolerance, spacing);

  // Before the drag: everything from nothing.
  Bench::Mesh mesh = b.mesh(first, tolerance);
  Bench::Direct direct = b.direct(first, c, tolerance, nullptr);
  Bench::Points points = b.points(first, spacing, nullptr, nullptr);
  if (b.failed) {
    std::printf("  a first picture failed\n");
    return;
  }
  std::printf(
      "  first picture: mesh %.3f s (%zu triangles), direct %.3f s (cells %.3f s, rays %.3f s), "
      "points %.3f s (%zu points)\n",
      mesh.seconds, mesh.job->surface().triangles.size() / 3, direct.seconds,
      direct.job->seconds_cells(), direct.job->seconds_rays(), points.seconds,
      points.job->cache()->points.size());
  gpu_line("mesh", mesh.job->gpu());
  gpu_line("direct", direct.job->gpu());
  gpu_line("points", points.job->gpu());
  b.memory("after the first pictures");
  std::printf("  on the page: mesh %.2f MB, direct %.2f MB a picture, points %.2f MB\n",
              megabytes(bytes_of(mesh.job->surface())), megabytes(bytes_of(direct.job->view())),
              megabytes(bytes_of(*points.job->cache())));
  b.compare(*first, c, mesh.job->surface(), direct.job->view(), *points.job->cache());

  // The drag. The plate ends at x = 30.
  std::shared_ptr<const api::Scene> before = first;
  std::shared_ptr<const view::WitnessCache> cache = points.job->cache();
  double sum_mesh = 0.0;
  double sum_direct = 0.0;
  double sum_points = 0.0;
  double sum_fresh = 0.0;
  int steps = 0;
  for (const double x : {17.0, 20.5, 24.0, 26.0, 29.0, 33.0, 37.0}) {
    std::string why;
    const api::NewSize size{"hole_x", x};
    const Clock::time_point start = Clock::now();
    if (!doc->set(std::span<const api::NewSize>(&size, 1), why)) {
      std::printf("  hole to x = %g refused: %s\n", x, why.c_str());
      b.failed = true;
      return;
    }
    const double edit = since(start);
    const std::shared_ptr<const api::Scene> now = doc->scene();
    mesh = b.mesh(now, tolerance);
    direct = b.direct(now, c, tolerance, nullptr);
    points = b.points(now, spacing, cache, before);
    const Bench::Points fresh = b.points(now, spacing, nullptr, nullptr);
    if (b.failed) {
      std::printf("  a picture failed at x = %g\n", x);
      return;
    }
    const view::Refilled& did = points.job->refilled();
    // The refilled cache against a new one. A kept witness keeps the ends it was given under the
    // design before, and the GPU's answers for the same place can differ in their last digits
    // from one design to the next. So two numbers: the points that differ at all, and those that
    // differ by more than the GPU was allowed (kAllowance), or in anything but where an end lies.
    const std::vector<view::Witness>& again = points.job->cache()->points;
    const std::vector<view::Witness>& anew = fresh.job->cache()->points;
    std::uint64_t differ = again.size() != anew.size();
    std::uint64_t beyond = differ;
    double most = 0.0;
    for (std::size_t n = 0; again.size() == anew.size() && n < anew.size(); ++n) {
      if (again[n] == anew[n]) continue;
      ++differ;
```
*… 56 more lines: [bench/surface_paths.cpp:470-605](vscode://file/C:/Users/3agamawy/fieldgeom/bench/surface_paths.cpp:470)*
<!-- context:end -->

## Connections
- [[Bench]] - `references` [EXTRACTED]
- [[bytes_of()_1]] - `calls` [EXTRACTED]
- [[gpu_line()]] - `calls` [EXTRACTED]
- [[main()_11]] - `calls` [EXTRACTED]
- [[megabytes()_2]] - `calls` [EXTRACTED]
- [[norm()_2]] - `calls` [INFERRED]
- [[plane_of()]] - `calls` [EXTRACTED]
- [[since()_5]] - `calls` [EXTRACTED]
- [[surface_paths.cpp]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_398
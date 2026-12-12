---
source_file: "bench/surface_paths.cpp"
type: "code"
community: "Community 398"
location: "L607"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_398
---

# spring()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[surface_paths.cpp]] · [bench/surface_paths.cpp:607](vscode://file/C:/Users/3agamawy/fieldgeom/bench/surface_paths.cpp:607)

```cpp
void spring(Bench& b, const std::string& file) {
  std::printf("SPRING: a file with freeform faces, from the side and at two grazing angles\n");
  const Clock::time_point start = Clock::now();
  const auto load = b.engine->load_file(file);
  if (load->wait() != api::JobState::Succeeded || load->scene() == nullptr ||
      load->scene()->program == nullptr) {
    std::printf("  not loaded\n");
    b.failed = true;
    return;
  }
  const std::shared_ptr<const api::Scene> scene = load->scene();
  const fg::Box3 box = scene->program->bounds;
  const Vec3 size = box.hi - box.lo;
  std::printf("  loaded in %.2f s\n", since(start));
  std::fflush(stdout);
  // The axis of the coil: the side of the box that differs most from the other two.
  const double sides[3] = {size.x, size.y, size.z};
  int axis = 0;
  double most = -1.0;
  for (int k = 0; k < 3; ++k) {
    const double apart =
        std::min(std::abs(sides[k] - sides[(k + 1) % 3]), std::abs(sides[k] - sides[(k + 2) % 3]));
    if (apart > most) {
      most = apart;
      axis = k;
    }
  }
  const double tolerance = norm(size) / 4000.0;
  const auto towards = [&](double degrees) {  // the angle between the line of sight and the axis
    const double a = degrees * 3.14159265358979323846 / 180.0;
    double v[3] = {0.0, 0.0, 0.0};
    v[axis] = std::cos(a);
    v[(axis + 1) % 3] = std::sin(a);
    return Vec3{v[0], v[1], v[2]};
  };
  const view::Camera side = b.camera(box, towards(90.0));
  const double spacing = plane_of(side).pixel;
  std::printf("  tolerance %.5f mm for mesh and direct, points %.4f mm apart (a pixel)\n",
              tolerance, spacing);

  const Bench::Mesh mesh = b.mesh(scene, tolerance);
  std::printf("  mesh after %.3f s\n", mesh.seconds);
  std::fflush(stdout);
  const Bench::Direct direct = b.direct(scene, side, tolerance, nullptr);
  std::printf("  direct after %.3f s\n", direct.seconds);
  std::fflush(stdout);
  const Bench::Points points = b.points(scene, spacing, nullptr, nullptr);
  std::printf("  points after %.3f s\n", points.seconds);
  std::fflush(stdout);
  if (b.failed) {
    std::printf("  a first picture failed\n");
    return;
  }
  std::printf(
      "  first picture: mesh %.3f s (%zu triangles), direct %.3f s (cells %.3f s, rays %.3f s), "
      "points %.3f s (%zu points, %zu cells without one)\n",
      mesh.seconds, mesh.job->surface().triangles.size() / 3, direct.seconds,
      direct.job->seconds_cells(), direct.job->seconds_rays(), points.seconds,
      points.job->cache()->points.size(), points.job->cache()->open.size());
  gpu_line("mesh", mesh.job->gpu());
  gpu_line("direct", direct.job->gpu());
  gpu_line("points", points.job->gpu());
  b.memory("with the spring loaded");
  std::printf("  on the page: mesh %.2f MB, direct %.2f MB a picture, points %.2f MB\n",
              megabytes(bytes_of(mesh.job->surface())), megabytes(bytes_of(direct.job->view())),
              megabytes(bytes_of(*points.job->cache())));
  std::printf("  from the side (90 degrees to the axis):\n");
  b.compare(*scene, side, mesh.job->surface(), direct.job->view(), *points.job->cache());
  for (const double degrees : {30.0, 12.0}) {
    const view::Camera grazing = b.camera(box, towards(degrees));
    const Bench::Direct again = b.direct(scene, grazing, tolerance, direct.job->occupancy());
    if (b.failed) return;
    std::printf(
        "  at %g degrees to the axis: direct %.3f s (cells %.3f, rays %.3f). Mesh and "
        "points: no request\n",
        degrees, again.seconds, again.job->seconds_cells(), again.job->seconds_rays());
    b.compare(*scene, grazing, mesh.job->surface(), again.job->view(), *points.job->cache());
  }
  b.engine->forget(scene);
}
```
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
- [[string_106]] - `references` [EXTRACTED]
- [[surface_paths.cpp]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_398
---
source_file: "bench/freeform_trial.cpp"
type: "code"
community: "Community 92"
location: "L518"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_92
---

# run()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

[bench/freeform_trial.cpp:518](vscode://file/C:/Users/3agamawy/fieldgeom/bench/freeform_trial.cpp:518)

```cpp
bool run(const std::string& file, const Settings& settings) {
  const auto engine = fg::api::Engine::create();
  const auto load = engine->load_file(file);
  const auto name = file.substr(file.find_last_of("/\\") + 1);
  if (load->wait() != fg::api::JobState::Succeeded || load->scene() == nullptr ||
      load->scene()->solids.empty()) {
    std::printf("%s: no solid (%s)\n", name.c_str(), load->failure().c_str());
    return false;
  }
  const std::shared_ptr<const fg::brep::FaceSet> set = load->scene()->solids[0].set;
  std::vector<const PatchFace*> faces;
  std::size_t leaves = 0;
  int most = 0;
  for (const fg::brep::PFace& f : set->data().faces) {
    if (f.free != nullptr) {
      faces.push_back(f.free.get());
      leaves += f.free->leaves();
      most = std::max(most, f.free->surface().size());
    }
  }
  if (faces.empty()) {
    std::printf("%s: no freeform face\n", name.c_str());
    return true;
  }
  const fg::Box3 box = set->info().bounds;
  const Vec3 size = box.hi - box.lo;
  std::printf("\n%s: %u faces, %zu freeform, %zu leaves, up to %d control points, %.0f mm\n",
              name.c_str(), set->info().faces, faces.size(), leaves, most, norm(size));
  const Clock::time_point start = Clock::now();
  const fg::trial::Part part = fg::brep::PatchExport::part(faces, 0.5 * (box.lo + box.hi));
  std::printf("  %zu pieces, %.1f MB, made in %.2f s on one thread\n", part.pieces.size(),
              static_cast<double>(part.pieces.size() * sizeof(fg::trial::Piece) +
                                  part.nodes.size() * sizeof(fg::trial::Node)) /
                  1048576.0,
              std::chrono::duration<double>(Clock::now() - start).count());
  std::fflush(stdout);
  std::mt19937_64 rng(0x5eed'0008);
  const auto unit = [&rng] { return static_cast<double>(rng() >> 11) * 0x1.0p-53; };
  bool good = true;
  for (const bool near : {false, true}) {
    std::vector<Vec3> points;
    while (points.size() < settings.points) {
      if (near) {
        Vec3 at;
        Vec3 normal;
        const auto which = static_cast<std::size_t>(unit() * static_cast<double>(faces.size()));
        if (fg::brep::PatchExport::place(*faces[which], unit, at, normal)) {
          points.push_back(at + (2.0 * unit() - 1.0) * normal);
        }
      } else {
        points.push_back({box.lo.x + (1.2 * unit() - 0.1) * size.x,
                          box.lo.y + (1.2 * unit() - 0.1) * size.y,
                          box.lo.z + (1.2 * unit() - 0.1) * size.z});
      }
    }
    std::vector<fg::trial::Query> queries(points.size());
    timed(points.size(), [&](std::size_t i) {
      queries[i] = {points[i], edge(set->data(), points[i])};
    });
    good = measure(*set, part, faces, queries, settings, near ? "near" : "around") && good;
  }
  return good;
}
```
<!-- context:end -->

## Connections
- [[dot-data()_1]] - `calls` [INFERRED]
- [[FaceSet_1]] - `references` [INFERRED]
- [[Settings_1]] - `references` [EXTRACTED]
- [[edge()]] - `calls` [EXTRACTED]
- [[freeform_trial.cpp]] - `contains` [EXTRACTED]
- [[freeform_trial.cpp_1]] - `contains` [EXTRACTED]
- [[main()_17]] - `calls` [EXTRACTED]
- [[measure()_1]] - `calls` [EXTRACTED]
- [[norm()_3]] - `calls` [INFERRED]
- [[string_143]] - `references` [EXTRACTED]
- [[timed()_1]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_92
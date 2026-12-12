---
source_file: "bench/surface_paths.cpp"
type: "code"
community: "Community 374"
location: "L413"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_374
---

# .compare()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[surface_paths.cpp]] · [bench/surface_paths.cpp:413](vscode://file/C:/Users/3agamawy/fieldgeom/bench/surface_paths.cpp:413)

```cpp
  // One camera on one scene: the three pictures against the same rays.
  void compare(const api::Scene& scene, const view::Camera& c, const fg::mesh::Surface& surface,
               const view::DirectView& picture, const view::WitnessCache& cache) {
    const Clock::time_point start = Clock::now();
    const std::vector<fg::query::RayHit> truth = truth_of(*scene.program, c, threads);
    std::printf("    the reference followed its rays in %.1f s\n", since(start));
    std::fflush(stdout);
    std::uint64_t certain = 0;
    std::uint64_t meets = 0;
    for (const fg::query::RayHit& r : truth) {
      certain += r.certain;
      meets += r.certain && r.hit;
    }
    std::printf(
        "    %u x %u pixels of %.4f mm, the reference is certain at %llu, %llu meet the part\n",
        c.width, c.rows, plane_of(c).pixel, static_cast<unsigned long long>(certain),
        static_cast<unsigned long long>(meets));
    print("mesh", judged(*scene.program, c, truth, drawn(surface, c), threads));
    print("direct", judged(*scene.program, c, truth, drawn(picture), threads));
    print("points", judged(*scene.program, c, truth, drawn(cache, c), threads));
    // As the points were drawn before their pieces, for the comparison of mark 143.
    print("round dots", judged(*scene.program, c, truth, drawn(cache, c, true), threads));
    std::fflush(stdout);
  }
```
<!-- context:end -->

## Connections
- [[Bench]] - `method` [EXTRACTED]
- [[Camera_6]] - `references` [EXTRACTED]
- [[DirectView]] - `references` [EXTRACTED]
- [[Scene_23]] - `references` [EXTRACTED]
- [[Surface_22]] - `references` [EXTRACTED]
- [[WitnessCache]] - `references` [EXTRACTED]
- [[drawn()]] - `calls` [EXTRACTED]
- [[judged()]] - `calls` [EXTRACTED]
- [[plane_of()]] - `calls` [EXTRACTED]
- [[since()_5]] - `calls` [EXTRACTED]
- [[truth_of()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_374
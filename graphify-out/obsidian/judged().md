---
source_file: "bench/surface_paths.cpp"
type: "code"
community: "Community 374"
location: "L255"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_374
---

# judged()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[surface_paths.cpp]] · [bench/surface_paths.cpp:255](vscode://file/C:/Users/3agamawy/fieldgeom/bench/surface_paths.cpp:255)

```cpp
Tally judged(const fg::compile::Program& program, const view::Camera& c,
             const std::vector<fg::query::RayHit>& truth, const Picture& p, unsigned threads) {
  std::vector<Tally> parts(threads);
  std::vector<std::thread> crew;
  for (unsigned k = 0; k < threads; ++k) {
    crew.emplace_back([&, k] {
      Tally& tally = parts[k];
      for (std::uint32_t row = k; row < c.rows; row += threads) {
        for (std::uint32_t column = 0; column < c.width; ++column) {
          const std::size_t n = std::size_t{row} * c.width + column;
          const fg::query::RayHit& ray = truth[n];
          const std::uint8_t label = p.label[n];
          ++tally.pixels;
          tally.shown += label == kShown;
          tally.not_proven += label == kNotProven;
          tally.no_claim += label == kNoClaim;
          if (!ray.certain) continue;
          ++tally.judged;
          tally.meets += ray.hit;
          const bool drawn = label == kShown || label == kNotProven;
          bool wrong = false;
          if (ray.hit && label == kNothing) ++tally.open;
          if (!ray.hit && drawn) {
            ++tally.closed;
            wrong = true;
          }
          if (drawn) {
            const view::Ray r = view::ray(c, column + 0.5, row + 0.5);
            const double stated = p.stated[n];
            const Vec3 at = r.origin + p.t[n] * r.way;
            if (least(fg::eval::evaluate(program, at).distance) > stated + 1e-9) {
              ++tally.astray;
              wrong = true;
            }
            // Behind the first wall: somewhere between the reference's hit and the shown point
            // the ray is farther from the surface than the path may be.
            if (ray.hit && !ray.started_inside && p.t[n] > ray.t + ray.within + stated) {
              bool left = false;
              for (int step = 1; step <= 8 && !left; ++step) {
                const double t = ray.t + (p.t[n] - ray.t) * step / 9.0;
                left = least(fg::eval::evaluate(program, r.origin + t * r.way).distance) >
                       stated + ray.within + 1e-9;
              }
              if (left) {
                ++tally.through;
                wrong = true;
              }
            }
          }
          tally.shown_wrong += wrong && label == kShown;
        }
      }
    });
  }
  for (std::thread& t : crew) t.join();
  Tally all;
  for (const Tally& t : parts) all += t;
  return all;
}
```
<!-- context:end -->

## Connections
- [[dot-compare()]] - `calls` [EXTRACTED]
- [[Camera_6]] - `references` [EXTRACTED]
- [[Picture]] - `references` [EXTRACTED]
- [[Program]] - `references` [EXTRACTED]
- [[RayHit]] - `references` [EXTRACTED]
- [[Tally_1]] - `references` [EXTRACTED]
- [[least()_3]] - `calls` [EXTRACTED]
- [[surface_paths.cpp]] - `contains` [EXTRACTED]
- [[vector_109]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_374
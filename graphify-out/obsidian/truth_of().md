---
source_file: "bench/surface_paths.cpp"
type: "code"
community: "Community 374"
location: "L235"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_374
---

# truth_of()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[surface_paths.cpp]] · [bench/surface_paths.cpp:235](vscode://file/C:/Users/3agamawy/fieldgeom/bench/surface_paths.cpp:235)

```cpp
// The reference's rays of one camera: followed once, used for every path.
std::vector<fg::query::RayHit> truth_of(const fg::compile::Program& program, const view::Camera& c,
                                        unsigned threads) {
  std::vector<fg::query::RayHit> out(std::size_t{c.width} * c.rows);
  const double reach = 4.0 * norm(program.bounds.hi - program.bounds.lo) + norm(c.eye - c.target);
  std::vector<std::thread> crew;
  for (unsigned k = 0; k < threads; ++k) {
    crew.emplace_back([&, k] {
      for (std::uint32_t row = k; row < c.rows; row += threads) {
        for (std::uint32_t column = 0; column < c.width; ++column) {
          const view::Ray r = view::ray(c, column + 0.5, row + 0.5);
          out[std::size_t{row} * c.width + column] =
              fg::query::ray_cast(program, r.origin, r.way, reach);
        }
      }
    });
  }
  for (std::thread& t : crew) t.join();
  return out;
}
```
<!-- context:end -->

## Connections
- [[dot-compare()]] - `calls` [EXTRACTED]
- [[Camera_6]] - `references` [EXTRACTED]
- [[Program]] - `references` [EXTRACTED]
- [[RayHit]] - `references` [EXTRACTED]
- [[norm()_2]] - `calls` [INFERRED]
- [[surface_paths.cpp]] - `contains` [EXTRACTED]
- [[vector_109]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_374
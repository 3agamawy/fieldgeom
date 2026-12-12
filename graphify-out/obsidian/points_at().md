---
source_file: "tests/seam_free_test.cpp"
type: "code"
community: "Community 301"
location: "L147"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_301
---

# points_at()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[seam_free_test.cpp]] · [tests/seam_free_test.cpp:147](vscode://file/C:/Users/3agamawy/fieldgeom/tests/seam_free_test.cpp:147)

```cpp
// Points in and around a shape, every second one next to its surface: 0.001 mm or 0.000001 mm
// from it, inside or outside.
std::vector<Vec3> points_at(const fg::compile::Program& program, double reach, std::mt19937_64& rng,
                            std::size_t count) {
  std::vector<Vec3> out(count);
  for (std::size_t i = 0; i < count; ++i) {
    Vec3 q{reach * any(rng), reach * any(rng), reach * any(rng)};
    if (i % 2 == 1) {
      const Answer s = fg::eval::evaluate(program, q).sample;
      const double off = (i % 4 == 1 ? 1e-3 : 1e-6) * (i % 8 < 4 ? 1.0 : -1.0);
      q = q - (s.value - off) * s.gradient;
    }
    out[i] = q;
  }
  return out;
}
```
<!-- context:end -->

## Connections
- [[Program]] - `references` [EXTRACTED]
- [[TEST()_27]] - `calls` [EXTRACTED]
- [[Vec3]] - `references` [EXTRACTED]
- [[mt19937_64_8]] - `references` [EXTRACTED]
- [[seam_free_test.cpp]] - `contains` [EXTRACTED]
- [[size_t_45]] - `references` [EXTRACTED]
- [[vector_118]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_301
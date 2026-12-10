---
source_file: "tests/bezier_test.cpp"
type: "code"
community: "Community 258"
location: "L310"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_258
---

# query_point()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[bezier_test.cpp]] · [tests/bezier_test.cpp:310](vscode://file/C:/Users/3agamawy/fieldgeom/tests/bezier_test.cpp:310)

```cpp
// Query points all around the stretch, and others a hair's breadth from it.
Vec3 query_point(const Ref& r, std::mt19937_64& rng, int j) {
  const Vec3 on = r.pts[rng() % r.pts.size()];
  switch (j % 4) {
    case 0:
      return on + random_point(rng, r.size);
    case 1:
      return on + random_point(rng, 0.05 * r.size);
    case 2:
      return on + std::pow(10.0, between(rng, -7.0, -1.0)) * random_direction(rng);
    default:
      return r.pts[0] + (r.pts.back() - r.pts[0]) * between(rng, -0.5, 1.5) +
             random_point(rng, 0.3 * r.size);
  }
}
```
<!-- context:end -->

## Connections
- [[Ref]] - `references` [EXTRACTED]
- [[TEST()_17]] - `calls` [EXTRACTED]
- [[Vec3]] - `references` [EXTRACTED]
- [[between()]] - `calls` [INFERRED]
- [[bezier_test.cpp]] - `contains` [EXTRACTED]
- [[mt19937_64_4]] - `references` [EXTRACTED]
- [[random_direction()]] - `calls` [EXTRACTED]
- [[random_point()]] - `calls` [INFERRED]

#graphify/code #graphify/EXTRACTED #community/Community_258
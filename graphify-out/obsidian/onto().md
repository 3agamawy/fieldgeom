---
source_file: "src/mesh/export.cpp"
type: "code"
community: "Community 211"
location: "L54"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_211
---

# onto()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[export.cpp]] · [src/mesh/export.cpp:54](vscode://file/C:/Users/3agamawy/fieldgeom/src/mesh/export.cpp:54)

```cpp
// The point nearest to x that lies on all the planes, or as near to all of them as can be. Planes
// that say the same thing twice (two faces that meet smoothly) count once.
Vec3 onto(const Vec3& x, std::span<const Plane> planes) {
  constexpr std::size_t kMost = 4;
  const std::size_t m = std::min(planes.size(), kMost);
  double gram[kMost][kMost] = {};
  double r[kMost] = {};
  for (std::size_t i = 0; i < m; ++i) {
    r[i] = dot(planes[i].n, planes[i].p - x);
    for (std::size_t j = 0; j < m; ++j) gram[i][j] = dot(planes[i].n, planes[j].n);
  }
  // Elimination with the largest diagonal first. A plane that the ones before it already fix is
  // left out: its diagonal has gone to nothing.
  double y[kMost] = {};
  std::size_t order[kMost] = {0, 1, 2, 3};
  bool used[kMost] = {};
  std::size_t rank = 0;
  double rows[kMost][kMost + 1] = {};
  for (std::size_t i = 0; i < m; ++i) {
    for (std::size_t j = 0; j < m; ++j) rows[i][j] = gram[i][j];
    rows[i][kMost] = r[i];
  }
  for (std::size_t step = 0; step < m; ++step) {
    std::size_t best = m;
    for (std::size_t i = 0; i < m; ++i) {
      if (!used[i] && (best == m || rows[i][i] > rows[best][best])) best = i;
    }
    if (best == m || !(rows[best][best] > 1e-9)) break;
    used[best] = true;
    order[rank++] = best;
    for (std::size_t i = 0; i < m; ++i) {
      if (i == best) continue;
      const double f = rows[i][best] / rows[best][best];
      if (f == 0.0) continue;
      for (std::size_t j = 0; j < m; ++j) rows[i][j] -= f * rows[best][j];
      rows[i][kMost] -= f * rows[best][kMost];
    }
  }
  Vec3 out = x;
  for (std::size_t s = 0; s < rank; ++s) {
    const std::size_t i = order[s];
    y[i] = rows[i][kMost] / rows[i][i];
    out = out + y[i] * planes[i].n;
  }
  return out;
}
```
<!-- context:end -->

## Connections
- [[Plane_1]] - `references` [EXTRACTED]
- [[Vec3]] - `references` [EXTRACTED]
- [[dot()_5]] - `calls` [INFERRED]
- [[export.cpp]] - `contains` [EXTRACTED]
- [[export_mesh()]] - `calls` [EXTRACTED]
- [[span_17]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_211
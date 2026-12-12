---
source_file: "tests/export_test.cpp"
type: "code"
community: "Community 211"
location: "L52"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_211
---

# to_box_edge()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[export_test.cpp]] · [tests/export_test.cpp:52](vscode://file/C:/Users/3agamawy/fieldgeom/tests/export_test.cpp:52)

```cpp
// How far q is from the nearest edge of a box with half sizes h about c, and from its nearest
// corner.
double to_box_edge(const Vec3& q, const Vec3& c, const Vec3& h) {
  const double d[3] = {std::abs(q.x - c.x) - h.x, std::abs(q.y - c.y) - h.y,
                       std::abs(q.z - c.z) - h.z};
  double best = 1e300;
  for (int along = 0; along < 3; ++along) {
    const int u = (along + 1) % 3;
    const int v = (along + 2) % 3;
    const double past = std::max(d[along], 0.0);
    best = std::min(best, std::sqrt(d[u] * d[u] + d[v] * d[v] + past * past));
  }
  return best;
}
```
<!-- context:end -->

## Connections
- [[TEST()_17]] - `calls` [EXTRACTED]
- [[Vec3]] - `references` [EXTRACTED]
- [[export_test.cpp]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_211
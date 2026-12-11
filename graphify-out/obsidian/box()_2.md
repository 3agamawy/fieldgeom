---
source_file: "tests/ray_test.cpp"
type: "code"
community: "Community 315"
location: "L21"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_315
---

# box()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[ray_test.cpp]] · [tests/ray_test.cpp:21](vscode://file/C:/Users/3agamawy/fieldgeom/tests/ray_test.cpp:21)

```cpp
double box(const Vec3& p, const Vec3& lo, const Vec3& hi) {
  const Vec3 c = 0.5 * (lo + hi);
  const Vec3 q{std::abs(p.x - c.x) - 0.5 * (hi.x - lo.x), std::abs(p.y - c.y) - 0.5 * (hi.y - lo.y),
               std::abs(p.z - c.z) - 0.5 * (hi.z - lo.z)};
  const Vec3 out{std::max(q.x, 0.0), std::max(q.y, 0.0), std::max(q.z, 0.0)};
  return norm(out) + std::min(std::max({q.x, q.y, q.z}), 0.0);
}
```
<!-- context:end -->

## Connections
- [[TEST()_22]] - `calls` [EXTRACTED]
- [[Vec3]] - `references` [EXTRACTED]
- [[known()]] - `calls` [EXTRACTED]
- [[ray_test.cpp]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_315
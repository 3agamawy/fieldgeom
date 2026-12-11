---
source_file: "src/graph/fingerprint.cpp"
type: "code"
community: "Community 131"
location: "L277"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_131
---

# comes_before()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[graphfingerprint.cpp]] · [src/graph/fingerprint.cpp:277](vscode://file/C:/Users/3agamawy/fieldgeom/src/graph/fingerprint.cpp:277)

```cpp
// An order of directions that does not depend on which of them a leaf calls its x: by the x
// coordinate, then y, then z, the larger first. The three axes come out as x, y, z.
bool comes_before(Vec3 a, Vec3 b) {
  a = either_way(a);
  b = either_way(b);
  const std::array<double, 3> by{a.x - b.x, a.y - b.y, a.z - b.z};
  for (const double v : by) {
    if (std::fabs(v) > 1e-9) return v > 0.0;
  }
  return false;
}
```
<!-- context:end -->

## Connections
- [[dot-leaf()_1]] - `calls` [EXTRACTED]
- [[Vec3]] - `references` [EXTRACTED]
- [[either_way()]] - `calls` [EXTRACTED]
- [[graphfingerprint.cpp]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_131
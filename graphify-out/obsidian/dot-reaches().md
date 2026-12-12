---
source_file: "src/scan/compare.cpp"
type: "code"
community: "Community 28"
location: "L137"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_28
---

# .reaches()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[compare.cpp]] · [src/scan/compare.cpp:137](vscode://file/C:/Users/3agamawy/fieldgeom/src/scan/compare.cpp:137)

```cpp
  // True when a triangle is within the reach of p. With `normal`, the normal of the part at p,
  // only a triangle that lies along the surface there counts: one whose plane is within 60
  // degrees of the part's. Which way round the scan winds its triangles does not matter.
  bool reaches(const Vec3& p, const Vec3* normal = nullptr) const {
    const auto found = cells_.find(key(cell(p.x), cell(p.y), cell(p.z)));
    if (found == cells_.end()) return false;
    for (const std::uint32_t t : found->second) {
      const Vec3& a = mesh_.points[mesh_.triangles[3 * t]];
      const Vec3& b = mesh_.points[mesh_.triangles[3 * t + 1]];
      const Vec3& c = mesh_.points[mesh_.triangles[3 * t + 2]];
      if (!(distance_to_triangle(p, a, b, c) <= reach_)) continue;
      if (normal == nullptr) return true;
      const Vec3 plane = cross(b - a, c - a);
      const double size = norm(plane) * norm(*normal);
      if (size > 0.0 && std::abs(dot(plane, *normal)) >= 0.5 * size) return true;
    }
    return false;
  }
```
<!-- context:end -->

## Connections
- [[dot-cell()]] - `calls` [EXTRACTED]
- [[dot-key()_3]] - `calls` [EXTRACTED]
- [[Grid]] - `method` [EXTRACTED]
- [[Vec3]] - `references` [EXTRACTED]
- [[cross()_3]] - `calls` [INFERRED]
- [[distance_to_triangle()]] - `calls` [EXTRACTED]
- [[dot()_5]] - `calls` [INFERRED]
- [[norm()_3]] - `calls` [INFERRED]

#graphify/code #graphify/EXTRACTED #community/Community_28
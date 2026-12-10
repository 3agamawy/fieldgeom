---
source_file: "tests/face_set_test.cpp"
type: "code"
community: "Community 175"
location: "L1196"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_175
---

# .distance()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[face_set_test.cpp]] · [tests/face_set_test.cpp:1196](vscode://file/C:/Users/3agamawy/fieldgeom/tests/face_set_test.cpp:1196)

```cpp
  double distance(Vec3 p) const {
    double flat = 1e300;
    bool inside = false;
    for (std::size_t i = 0; i < corner.size(); ++i) {
      const Vec3 a = corner[i];
      const Vec3 b = corner[(i + 1) % corner.size()];
      const double ex = b.x - a.x;
      const double ey = b.y - a.y;
      const double t =
          std::clamp(((p.x - a.x) * ex + (p.y - a.y) * ey) / (ex * ex + ey * ey), 0.0, 1.0);
      flat = std::min(flat, std::hypot(p.x - a.x - t * ex, p.y - a.y - t * ey));
      if ((a.y > p.y) != (b.y > p.y) && p.x < a.x + (p.y - a.y) / ey * ex) {
        inside = !inside;
      }
    }
    for (const Vec3& h : hole) {
      const double off = std::hypot(p.x - h.x, p.y - h.y) - h.z;
      flat = std::min(flat, std::fabs(off));
      inside = inside && off > 0.0;
    }
    flat = inside ? -flat : flat;
    const double up = std::fabs(p.z) - kHalf;
    return std::min(std::max(flat, up), 0.0) + std::hypot(std::max(flat, 0.0), std::max(up, 0.0));
  }
```
<!-- context:end -->

## Connections
- [[Star]] - `method` [EXTRACTED]
- [[Vec3]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_175
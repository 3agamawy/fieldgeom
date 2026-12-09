---
source_file: "tests/face_set_test.cpp"
type: "code"
community: "Community 242"
location: "L1518"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_242
---

# .distance()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[face_set_test.cpp]] · [tests/face_set_test.cpp:1518](vscode://file/C:/Users/3agamawy/fieldgeom/tests/face_set_test.cpp:1518)

```cpp
  // The signed distance, from the trapezoid that the solid turns about its axis.
  double distance(Vec3 p) const {
    const Vec3 d = p - base;
    double h = fg::dot(d, axis);
    const double rho = fg::norm(d - h * axis);
    double a0 = r0();
    double a1 = r1();
    double top = height;
    if (pointed()) {
      a0 = 0.0;
      a1 = -height * std::tan(angle);
      top = -height;
    }
    const auto segment = [&](double x0, double y0, double x1, double y1) {
      const double ex = x1 - x0;
      const double ey = y1 - y0;
      const double t =
          std::clamp(((rho - x0) * ex + (h - y0) * ey) / (ex * ex + ey * ey), 0.0, 1.0);
      return std::hypot(rho - x0 - t * ex, h - y0 - t * ey);
    };
    double off = std::min({segment(a0, 0.0, a1, top), segment(a1, top, 0.0, top)});
    if (a0 > 0.0) {
      off = std::min(off, segment(0.0, 0.0, a0, 0.0));
    }
    const bool inside = h >= 0.0 && h <= top && rho <= a0 + (a1 - a0) * h / top;
    return inside ? -off : off;
  }
```
<!-- context:end -->

## Connections
- [[dot-pointed()]] - `calls` [EXTRACTED]
- [[dot-r0()]] - `calls` [EXTRACTED]
- [[dot-r1()]] - `calls` [EXTRACTED]
- [[Frustum]] - `method` [EXTRACTED]
- [[Vec3]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_242
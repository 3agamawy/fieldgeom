---
source_file: "tests/cut_support.h"
type: "code"
community: "Community 367"
location: "L64"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_367
---

# plain_tool()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[cut_support.h]] · [tests/cut_support.h:64](vscode://file/C:/Users/3agamawy/fieldgeom/tests/cut_support.h:64)

```cpp
// The distance from (r, z) to a tool of one stage with its tip at z = 0, from the outline of the
// tool taken piece by piece: the flat of the end, the arc of the corner, the flank and the top.
// Negative inside. Plain numbers, and none of the engine's formulas.
inline double plain_tool(double radius, double corner, double length, double r, double z) {
  const auto to_segment = [](double px, double py, double ax, double ay, double bx, double by) {
    const double dx = bx - ax;
    const double dy = by - ay;
    const double len2 = dx * dx + dy * dy;
    const double t =
        len2 > 0.0 ? std::clamp(((px - ax) * dx + (py - ay) * dy) / len2, 0.0, 1.0) : 0.0;
    return std::hypot(px - ax - t * dx, py - ay - t * dy);
  };
  r = std::fabs(r);
  const double w = radius - corner;
  double d = std::min({to_segment(r, z, 0.0, 0.0, w, 0.0),                // the flat of the end
                       to_segment(r, z, radius, corner, radius, length),  // the flank
                       to_segment(r, z, 0.0, length, radius, length)});   // the top
  if (corner > 0.0) {
    // The arc from (w, 0) to (radius, corner) about (w, corner).
    const double ux = r - w;
    const double uy = z - corner;
    if (ux >= 0.0 && uy <= 0.0) {
      d = std::min(d, std::fabs(std::hypot(ux, uy) - corner));
    }
  }
  const bool in_corner = r > w && z < corner;
  const bool inside = z >= 0.0 && z <= length && r <= radius &&
                      (!in_corner || std::hypot(r - w, z - corner) <= corner);
  return inside ? -d : d;
}
```
<!-- context:end -->

## Connections
- [[cut_support.h]] - `contains` [EXTRACTED]
- [[plain_swept()_1]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_367
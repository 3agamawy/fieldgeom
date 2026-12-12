---
source_file: "src/sweep/profile.cpp"
type: "code"
community: "Community 28"
location: "L94"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_28
---

# stage_slope()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[profile.cpp]] · [src/sweep/profile.cpp:94](vscode://file/C:/Users/3agamawy/fieldgeom/src/sweep/profile.cpp:94)

```cpp
Slope stage_slope(const Stage& s, double r, double z) {
  const double radius = s.radius.mid();
  const double corner = s.corner.mid();
  const double top = s.top.mid();
  if (z > top) {
    const double dr = std::max(r - radius, 0.0);
    const double dz = z - top;
    const double len = hypot2(dr, dz);
    return len > 0.0 ? Slope{dr / len, dz / len} : Slope{0.0, 1.0};
  }
  const double qx = r - (radius - corner);
  const double qy = (s.bottom.mid() + corner) - z;
  const double ox = std::max(qx, 0.0);
  const double oy = std::max(qy, 0.0);
  const double out = hypot2(ox, oy);
  const double strip = out + std::min(std::max(qx, qy), 0.0) - corner;
  if (z - top > strip) {
    return {0.0, 1.0};
  }
  if (out > 0.0) {
    return {ox / out, -oy / out};
  }
  return qx > qy ? Slope{1.0, 0.0} : Slope{0.0, -1.0};
}
```
<!-- context:end -->

## Connections
- [[dot-mid()_1]] - `calls` [INFERRED]
- [[Slope]] - `references` [EXTRACTED]
- [[Stage]] - `references` [EXTRACTED]
- [[Sweptsample()]] - `calls` [INFERRED]
- [[hypot2()]] - `calls` [INFERRED]
- [[profile.cpp]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_28
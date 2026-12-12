---
source_file: "src/sweep/profile.cpp"
type: "code"
community: "Community 40"
location: "L13"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_40
---

# cutting_stage()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[profile.cpp]] · [src/sweep/profile.cpp:13](vscode://file/C:/Users/3agamawy/fieldgeom/src/sweep/profile.cpp:13)

```cpp
Stage cutting_stage(double radius, double corner, double length) {
  Stage s;
  s.radius = Interval(radius);
  s.corner = Interval(corner);
  s.bottom = Interval(0.0);
  s.top = Interval(length);
  s.role = SurfaceRole::CuttingFlute;
  return s;
}
```
<!-- context:end -->

## Connections
- [[Stage]] - `references` [EXTRACTED]
- [[ball_end()]] - `calls` [EXTRACTED]
- [[bull_nose()]] - `calls` [EXTRACTED]
- [[flat_end()]] - `calls` [EXTRACTED]
- [[profile.cpp]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_40
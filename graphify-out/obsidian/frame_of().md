---
source_file: "src/api/simulator.cpp"
type: "code"
community: "Community 150"
location: "L59"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_150
---

# frame_of()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[simulator.cpp]] · [src/api/simulator.cpp:59](vscode://file/C:/Users/3agamawy/fieldgeom/src/api/simulator.cpp:59)

```cpp
bool frame_of(const compile::Placement& place, Frame3& out) {
  out = {};
  if (place.identity) return true;
  if (std::fabs(place.stretch.mid() - 1.0) > 1e-9) return false;
  const IAffine& a = place.to_local;
  const auto row = [&a](int i) { return Vec3{a.m[i][0].mid(), a.m[i][1].mid(), a.m[i][2].mid()}; };
  out.x = row(0);
  out.y = row(1);
  out.z = row(2);
  const Vec3 c{a.c.x.mid(), a.c.y.mid(), a.c.z.mid()};
  out.origin = -(c.x * out.x + c.y * out.y + c.z * out.z);
  return true;
}
```
<!-- context:end -->

## Connections
- [[dot-create()_2]] - `calls` [INFERRED]
- [[dot-mid()_1]] - `calls` [INFERRED]
- [[dot-place()]] - `calls` [EXTRACTED]
- [[Frame3]] - `references` [EXTRACTED]
- [[Placement_2]] - `references` [EXTRACTED]
- [[simulator.cpp]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_150
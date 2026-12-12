---
source_file: "src/boundary/curves.cpp"
type: "code"
community: "Community 20"
location: "L486"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_20
---

# frame_about()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[curves.cpp]] · [src/boundary/curves.cpp:486](vscode://file/C:/Users/3agamawy/fieldgeom/src/boundary/curves.cpp:486)

```cpp
Frame3 frame_about(const Vec3& origin, const Vec3& z) {
  Frame3 f;
  f.origin = origin;
  f.z = unit(z);
  const double x = std::fabs(f.z.x);
  const double y = std::fabs(f.z.y);
  const double w = std::fabs(f.z.z);
  const Vec3 least = x <= y && x <= w ? Vec3{1, 0, 0} : (y <= w ? Vec3{0, 1, 0} : Vec3{0, 0, 1});
  f.x = unit(cross(least, f.z));
  f.y = cross(f.z, f.x);
  return f;
}
```
<!-- context:end -->

## Connections
- [[dot-split()_1]] - `calls` [INFERRED]
- [[dot-stretch()]] - `calls` [INFERRED]
- [[dot-take_apart()]] - `calls` [INFERRED]
- [[Frame3]] - `references` [EXTRACTED]
- [[Vec3]] - `references` [EXTRACTED]
- [[add_line()]] - `calls` [EXTRACTED]
- [[cross()_3]] - `calls` [INFERRED]
- [[curves.cpp]] - `contains` [EXTRACTED]
- [[followed()]] - `calls` [EXTRACTED]
- [[meet()_1]] - `calls` [EXTRACTED]
- [[pipe_and_bend()]] - `calls` [EXTRACTED]
- [[unit()_3]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_20
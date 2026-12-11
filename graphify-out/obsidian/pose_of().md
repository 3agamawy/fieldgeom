---
source_file: "apps/fg/simulate.cpp"
type: "code"
community: "Community 111"
location: "L84"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_111
---

# pose_of()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[simulate.cpp]] · [apps/fg/simulate.cpp:84](vscode://file/C:/Users/3agamawy/fieldgeom/apps/fg/simulate.cpp:84)

```cpp
brick::Pose pose_of(const Vec3& at, const Vec3& axis, std::uint32_t run) {
  // From +z to the axis. Straight down, it is turned over about x.
  brick::Pose p{at.x, at.y, at.z, {0.0F, 1.0F, 0.0F, 0.0F}, run, 0};
  if (axis.z > -1.0 + 1e-6) {
    p.turn[0] = static_cast<float>(1.0 + axis.z);
    p.turn[1] = static_cast<float>(-axis.y);
    p.turn[2] = static_cast<float>(axis.x);
  }
  return p;
}
```
<!-- context:end -->

## Connections
- [[Pose]] - `references` [EXTRACTED]
- [[Vec3]] - `references` [EXTRACTED]
- [[add_motion()]] - `calls` [EXTRACTED]
- [[simulate.cpp]] - `contains` [EXTRACTED]
- [[uint32_t_6]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_111
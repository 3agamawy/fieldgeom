---
source_file: "tests/face_set_test.cpp"
type: "code"
community: "Community 242"
location: "L1504"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_242
---

# .box()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[face_set_test.cpp]] · [tests/face_set_test.cpp:1504](vscode://file/C:/Users/3agamawy/fieldgeom/tests/face_set_test.cpp:1504)

```cpp
  // The box of the solid: that of its round ends, and of its apex when it has one.
  Box3 box() const {
    const auto round = [&](Vec3 c, double r) {
      const Vec3 half{r * std::sqrt(std::max(0.0, 1.0 - axis.x * axis.x)),
                      r * std::sqrt(std::max(0.0, 1.0 - axis.y * axis.y)),
                      r * std::sqrt(std::max(0.0, 1.0 - axis.z * axis.z))};
      return Box3{c - half, c + half};
    };
    if (pointed()) {
      return fg::hull(Box3{base, base}, round(base - height * axis, -height * std::tan(angle)));
    }
    return fg::hull(round(base, r0()), round(base + height * axis, r1()));
  }
```
<!-- context:end -->

## Connections
- [[dot-pointed()]] - `calls` [EXTRACTED]
- [[dot-r0()]] - `calls` [EXTRACTED]
- [[dot-r1()]] - `calls` [EXTRACTED]
- [[Box3]] - `references` [EXTRACTED]
- [[Frustum]] - `method` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_242
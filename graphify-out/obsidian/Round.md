---
source_file: "src/feature/recognise.cpp"
type: "code"
community: "Community 28"
location: "L22"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_28
---

# Round

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[recognise.cpp]] · [src/feature/recognise.cpp:22](vscode://file/C:/Users/3agamawy/fieldgeom/src/feature/recognise.cpp:22)

```cpp
// One round surface: at the point o + w z of its axis its radius is r0 + k w.
struct Round {
  Vec3 o;
  Vec3 z;
  Vec3 x;  // square to z: angles are counted from it, towards y
  Vec3 y;
  double r0 = 0.0;
  double k = 0.0;
  double radius(double w) const { return r0 + k * w; }
  double along(const Vec3& p) const { return dot(p - o, z); }
  double off_axis(const Vec3& p) const {
    const Vec3 d = p - o;
    return norm(d - dot(d, z) * z);
  }
  Vec3 on_axis(double w) const { return o + w * z; }
  Vec3 at(double w, double rho, double angle) const {
    return o + w * z + rho * (std::cos(angle) * x + std::sin(angle) * y);
  }
};
```
<!-- context:end -->

## Connections
- [[dot-along()_3]] - `method` [EXTRACTED]
- [[dot-at()_5]] - `method` [EXTRACTED]
- [[dot-off_axis()]] - `method` [EXTRACTED]
- [[dot-on_axis()]] - `method` [EXTRACTED]
- [[dot-radius()_1]] - `method` [EXTRACTED]
- [[dot-rim()]] - `references` [EXTRACTED]
- [[Vec3]] - `references` [EXTRACTED]
- [[Wall_1]] - `references` [EXTRACTED]
- [[k_5]] - `defines` [EXTRACTED]
- [[o_3]] - `defines` [EXTRACTED]
- [[r0]] - `defines` [EXTRACTED]
- [[recognise.cpp]] - `contains` [EXTRACTED]
- [[round_of()]] - `references` [EXTRACTED]
- [[same_axis()]] - `references` [EXTRACTED]
- [[same_round()]] - `references` [EXTRACTED]
- [[slope_along()]] - `references` [EXTRACTED]
- [[x_16]] - `defines` [EXTRACTED]
- [[y_13]] - `defines` [EXTRACTED]
- [[z_17]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_28
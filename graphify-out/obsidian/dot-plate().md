---
source_file: "src/compile/formula_edges.cpp"
type: "code"
community: "Community 28"
location: "L135"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_28
---

# .plate()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[formula_edges.cpp]] · [src/compile/formula_edges.cpp:135](vscode://file/C:/Users/3agamawy/fieldgeom/src/compile/formula_edges.cpp:135)

```cpp
  void plate(std::uint32_t i, const f::Step& step, const Formula::Shape& s, Vec3 at,
             const Vec3* axis) {
    const double* k = s.k;
    const auto put = [&](Surface::Kind kind, Vec3 c, Vec3 n, double r, double tube,
                         std::uint32_t face) {
      for (const Surface& old : surfaces_) {  // a slot has the same corner twice
        if (old.step == i && old.kind == kind && kind != Surface::kPlane &&
            norm(old.c - c) < kTouch && std::fabs(dot(old.n, n)) > 0.5) {
          return;
        }
      }
      surfaces_.push_back({kind, c, n, r, tube, i, face});
    };
    const bool low = (step.open & 1U) == 0U;
    if (low) put(Surface::kPlane, at - k[2] * axis[2], -1.0 * axis[2], 0.0, 0.0, 0);
    if ((step.open & 2U) == 0U) put(Surface::kPlane, at + k[2] * axis[2], axis[2], 0.0, 0.0, 1);
    const Vec3 floor = at - (k[2] - s.round) * axis[2];
    for (std::uint32_t side = 0; side < 4; ++side) {
      const int along = side < 2 ? 1 : 0;  // the straight side goes along this one
      const int out = 1 - along;
      if (k[along] <= 0.0) continue;
      const Vec3 n = ((side & 1U) != 0U ? 1.0 : -1.0) * axis[out];
      put(Surface::kPlane, at + (k[out] + k[3]) * n, n, 0.0, 0.0, 2 + side);
      if (s.round > 0.0 && low) {
        put(Surface::kCylinder, floor + (k[out] + k[3] - s.round) * n, axis[along], s.round, 0.0,
            10 + side);
      }
    }
    for (std::uint32_t corner = 0; corner < 4; ++corner) {
      const Vec3 to = ((corner & 1U) != 0U ? k[0] : -k[0]) * axis[0] +
                      ((corner & 2U) != 0U ? k[1] : -k[1]) * axis[1];
      put(Surface::kCylinder, at + to, axis[2], k[3], 0.0, 6 + corner);
      if (s.round > 0.0 && low) {
        const double ring = k[3] - s.round;
        if (ring > 1e-9 * k[3]) {
          put(Surface::kRing, floor + to, axis[2], ring, s.round, 14 + corner);
        } else {
          put(Surface::kBall, floor + to, axis[2], s.round, 0.0, 14 + corner);
        }
      }
    }
  }
```
<!-- context:end -->

## Connections
- [[dot-add()_11]] - `calls` [EXTRACTED]
- [[Finder]] - `method` [EXTRACTED]
- [[Shape_17]] - `references` [EXTRACTED]
- [[Step_8]] - `references` [EXTRACTED]
- [[TEST()_4]] - `calls` [INFERRED]
- [[Vec3]] - `references` [EXTRACTED]
- [[dot()_5]] - `calls` [INFERRED]
- [[norm()_2]] - `calls` [INFERRED]
- [[uint32_t_62]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_28
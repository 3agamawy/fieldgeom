---
source_file: "src/compile/formula_edges.cpp"
type: "code"
community: "Community 240"
location: "L75"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_240
---

# .add()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[formula_edges.cpp]] · [src/compile/formula_edges.cpp:75](vscode://file/C:/Users/3agamawy/fieldgeom/src/compile/formula_edges.cpp:75)

```cpp
  // ------------------------------------------------------------------------------- the faces
  void add(std::uint32_t i) {
    const f::Step& step = formula_.steps[i];
    const Formula::Shape& s = formula_.shapes[i];
    const Vec3 at{s.at[0], s.at[1], s.at[2]};
    const Vec3 axis[3] = {{s.turn[0][0], s.turn[0][1], s.turn[0][2]},
                          {s.turn[1][0], s.turn[1][1], s.turn[1][2]},
                          {s.turn[2][0], s.turn[2][1], s.turn[2][2]}};
    const auto put = [&](Surface::Kind kind, Vec3 c, Vec3 n, double r, double tube,
                         std::uint32_t face) {
      if (((step.open >> face) & 1U) == 0U || face >= 18U) {
        surfaces_.push_back({kind, c, n, r, tube, i, face});
      }
    };
    const double* k = s.k;
    switch (s.kind) {
      case 0: {
        const Vec3 n = k[0] * axis[0] + k[1] * axis[1] + k[2] * axis[2];
        put(Surface::kPlane, at + k[3] * n, n, 0.0, 0.0, 0);
        break;
      }
      case 1:
        put(Surface::kBall, at, axis[2], k[0], 0.0, 0);
        break;
      case 2:
        for (std::uint32_t face = 0; face < 6; ++face) {
          const Vec3 n = ((face & 1U) != 0U ? 1.0 : -1.0) * axis[face / 2U];
          put(Surface::kPlane, at + k[face / 2U] * n, n, 0.0, 0.0, face);
        }
        break;
      case 3:
        put(Surface::kCylinder, at, axis[2], k[0], 0.0, 0);
        put(Surface::kPlane, at - k[1] * axis[2], -1.0 * axis[2], 0.0, 0.0, 1);
        put(Surface::kPlane, at + k[1] * axis[2], axis[2], 0.0, 0.0, 2);
        break;
      case 4:
        put(Surface::kCylinder, at, axis[2], k[0], 0.0, 0);
        put(Surface::kBall, at - k[1] * axis[2], axis[2], k[0], 0.0, 1);
        put(Surface::kBall, at + k[1] * axis[2], axis[2], k[0], 0.0, 2);
        break;
      case 5: {
        const double slope = (k[1] - k[0]) / (2.0 * k[2]);
        if (std::fabs(slope) < kParallel) {
          put(Surface::kCylinder, at, axis[2], k[0], 0.0, 0);
        } else {
          const Vec3 tip = at + (-k[2] - k[0] / slope) * axis[2];
          put(Surface::kCone, tip, (slope > 0.0 ? 1.0 : -1.0) * axis[2], std::fabs(slope), 0.0, 0);
          if (k[0] <= 0.0 || k[1] <= 0.0) point(tip, (slope > 0.0 ? 1.0 : -1.0) * axis[2], i);
        }
        if (k[0] > 0.0) put(Surface::kPlane, at - k[2] * axis[2], -1.0 * axis[2], 0.0, 0.0, 1);
        if (k[1] > 0.0) put(Surface::kPlane, at + k[2] * axis[2], axis[2], 0.0, 0.0, 2);
        break;
      }
      case 6:
        put(Surface::kRing, at, axis[2], k[0], k[1], 0);
        break;
      default:
        plate(i, step, s, at, axis);
        break;
    }
  }
```
<!-- context:end -->

## Connections
- [[dot-plate()]] - `calls` [EXTRACTED]
- [[dot-point()_1]] - `calls` [EXTRACTED]
- [[dot-run()_7]] - `calls` [EXTRACTED]
- [[Finder]] - `method` [EXTRACTED]
- [[uint32_t_45]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_240
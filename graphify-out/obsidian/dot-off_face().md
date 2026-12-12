---
source_file: "src/compile/formula_edges.cpp"
type: "code"
community: "Community 28"
location: "L243"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_28
---

# .off_face()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[formula_edges.cpp]] · [src/compile/formula_edges.cpp:243](vscode://file/C:/Users/3agamawy/fieldgeom/src/compile/formula_edges.cpp:243)

```cpp
  // How far w is at least from the face itself, where its surface goes on beyond it.
  double off_face(const Surface& f, Vec3 w) const {
    const Formula::Shape& s = formula_.shapes[f.step];
    const std::uint32_t open = formula_.steps[f.step].open;
    const double d[3] = {w.x - s.at[0], w.y - s.at[1], w.z - s.at[2]};
    double q[3];
    for (int i = 0; i < 3; ++i) {
      q[i] = s.turn[i][0] * d[0] + s.turn[i][1] * d[1] + s.turn[i][2] * d[2];
    }
    const double* k = s.k;
    double off = 0.0;
    // x is beyond `end`, unless that end (a bit of `open`) goes on.
    const auto up_to = [&](double x, double end, std::uint32_t bit) {
      if (((open >> bit) & 1U) == 0U) off = std::max(off, x - end);
    };
    const double rho = hypot2(q[0], q[1]);
    switch (s.kind) {
      case 2:
        for (std::uint32_t i = 0; i < 3; ++i) {
          if (i == f.face / 2U) continue;
          up_to(-q[i], k[i], 2U * i);
          up_to(q[i], k[i], 2U * i + 1U);
        }
        return off;
      case 3:
      case 5: {
        const double half = s.kind == 3 ? k[1] : k[2];
        if (f.face == 0U) {
          up_to(-q[2], half, 1U);
          up_to(q[2], half, 2U);
          return off;
        }
        return std::max(0.0, rho - (s.kind == 3 || f.face == 1U ? k[0] : k[1]));
      }
      case f::kPlate:
        break;
      default:
        return 0.0;
    }
    const double a = std::fabs(q[0]) - k[0];
    const double b = std::fabs(q[1]) - k[1];
    if (f.face < 2U) {
      const double outline = (a > 0.0 && b > 0.0 ? hypot2(a, b) : std::max(a, b)) - k[3];
      return std::max(0.0, outline + (f.face == 0U ? s.round : 0.0));
    }
    const bool round = f.face >= 10U;
    const std::uint32_t part = round ? f.face - 8U : f.face;
    if (round) {
      off = std::max(off, q[2] + k[2] - s.round);
    } else {
      up_to(q[2], k[2], 1U);
      up_to(-q[2], k[2] - s.round, 0U);
    }
    if (part < 4U) return std::max(off, b);
    if (part < 6U) return std::max(off, a);
    // A corner. Two of them are one where the plate has no straight side between them.
    if (k[0] > 0.0) off = std::max(off, k[0] - (((part - 6U) & 1U) != 0U ? q[0] : -q[0]));
    if (k[1] > 0.0) off = std::max(off, k[1] - (((part - 6U) & 2U) != 0U ? q[1] : -q[1]));
    return off;
  }
```
<!-- context:end -->

## Connections
- [[dot-meet_somehow()]] - `calls` [EXTRACTED]
- [[dot-walk()_1]] - `calls` [EXTRACTED]
- [[Finder]] - `method` [EXTRACTED]
- [[Surface_1]] - `references` [EXTRACTED]
- [[Vec3]] - `references` [EXTRACTED]
- [[hypot2()]] - `calls` [INFERRED]

#graphify/code #graphify/EXTRACTED #community/Community_28
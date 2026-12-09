---
source_file: "src/compile/formula.cpp"
type: "code"
community: "Community 168"
location: "L430"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_168
---

# .open_cone()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[formula.cpp]] · [src/compile/formula.cpp:430](vscode://file/C:/Users/3agamawy/fieldgeom/src/compile/formula.cpp:430)

```cpp
  // Only its wide end: its side goes on from there.
  std::uint32_t open_cone(const Shape& s) const {
    const Vec3 half = 0.5 * (program_.bounds.hi - program_.bounds.lo);
    double mid = 0.0;
    for (int j = 0; j < 3; ++j) mid += s.turn[2][j] * (out_.centre[j] - s.at[j]);
    const double reach = std::fabs(s.turn[2][0]) * half.x + std::fabs(s.turn[2][1]) * half.y +
                         std::fabs(s.turn[2][2]) * half.z;
    if (s.k[1] > s.k[0]) return mid + reach < s.k[2] - 1e-6 ? 4U : 0U;
    return s.k[0] > s.k[1] && mid - reach > -s.k[2] + 1e-6 ? 2U : 0U;
  }
```
<!-- context:end -->

## Connections
- [[dot-open_faces()]] - `calls` [EXTRACTED]
- [[Maker]] - `method` [EXTRACTED]
- [[Shape_13]] - `references` [EXTRACTED]
- [[uint32_t_28]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_168
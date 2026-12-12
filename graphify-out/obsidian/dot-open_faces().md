---
source_file: "src/compile/formula.cpp"
type: "code"
community: "Community 342"
location: "L409"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_342
---

# .open_faces()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[formula.cpp]] · [src/compile/formula.cpp:409](vscode://file/C:/Users/3agamawy/fieldgeom/src/compile/formula.cpp:409)

```cpp
  // The flat faces of a cut that the whole part is on the inner side of. Cutting on beyond them
  // takes nothing more away, and their distance would only be in the way.
  std::uint32_t open_faces(const Shape& s) const {
    const int first = s.kind == 2 ? 0 : 2;  // axis
    const int low = s.kind == 2 ? 0 : (s.kind == 3 ? 1 : 0);
    if (s.kind == 5) return open_cone(s);
    if (s.kind != 2 && s.kind != 3 && s.kind != f::kPlate) return 0;
    std::uint32_t open = 0;
    const Vec3 half = 0.5 * (program_.bounds.hi - program_.bounds.lo);
    for (int i = first; i < 3; ++i) {
      double mid = 0.0;
      for (int j = 0; j < 3; ++j) mid += s.turn[i][j] * (out_.centre[j] - s.at[j]);
      const double reach = std::fabs(s.turn[i][0]) * half.x + std::fabs(s.turn[i][1]) * half.y +
                           std::fabs(s.turn[i][2]) * half.z;
      const double k = s.kind == 3 ? s.k[1] : s.k[i];
      const int face = low + 2 * i - (s.kind == 2 ? 0 : 4);
      if (mid - reach > -k + 1e-6) open |= 1U << face;
      if (mid + reach < k - 1e-6) open |= 1U << (face + 1);
    }
    return open == 63U ? 0U : open;
  }
```
<!-- context:end -->

## Connections
- [[dot-leaf()_2]] - `calls` [EXTRACTED]
- [[dot-open_cone()]] - `calls` [EXTRACTED]
- [[Maker]] - `method` [EXTRACTED]
- [[Shape_18]] - `references` [EXTRACTED]
- [[uint32_t_74]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_342
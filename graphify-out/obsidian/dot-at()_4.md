---
source_file: "src/compile/formula.cpp"
type: "code"
community: "Community 293"
location: "L153"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_293
---

# .at()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[formula.cpp]] · [src/compile/formula.cpp:153](vscode://file/C:/Users/3agamawy/fieldgeom/src/compile/formula.cpp:153)

```cpp
  // Where the origin of s is in the frame of `in`, against (x, y, z).
  static bool at(const Shape& in, const Shape& s, double x, double y, double z, double size) {
    for (int j = 0; j < 3; ++j) {
      const double want = in.at[j] + x * in.turn[0][j] + y * in.turn[1][j] + z * in.turn[2][j];
      if (std::fabs(s.at[j] - want) > kSame * size) return false;
    }
    return true;
  }
```
<!-- context:end -->

## Connections
- [[dot-crossed()]] - `calls` [EXTRACTED]
- [[dot-find_one()]] - `calls` [EXTRACTED]
- [[dot-rounded()]] - `calls` [EXTRACTED]
- [[Plates]] - `method` [EXTRACTED]
- [[Shape_18]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_293
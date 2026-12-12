---
source_file: "src/compile/formula.cpp"
type: "code"
community: "Community 293"
location: "L176"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_293
---

# .corners()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[formula.cpp]] · [src/compile/formula.cpp:176](vscode://file/C:/Users/3agamawy/fieldgeom/src/compile/formula.cpp:176)

```cpp
  // Finds the same thing at all corners, in the order -x-y, +x-y, -x+y, +x+y.
  bool corners(const Shape& plate, std::uint32_t kind, double z, double k0, double k1,
               std::size_t* found) const {
    for (int i = 0; i < 4; ++i) {
      found[i] = find_one(plate, kind, (i & 1) != 0 ? plate.k[0] : -plate.k[0],
                          (i & 2) != 0 ? plate.k[1] : -plate.k[1], z, 2, k0, k1);
      if (found[i] == group_.size()) return false;
    }
    return true;
  }
```
<!-- context:end -->

## Connections
- [[dot-crossed()]] - `calls` [EXTRACTED]
- [[dot-find_one()]] - `calls` [EXTRACTED]
- [[dot-rounded()]] - `calls` [EXTRACTED]
- [[dot-slot()]] - `calls` [EXTRACTED]
- [[Plates]] - `method` [EXTRACTED]
- [[Shape_18]] - `references` [EXTRACTED]
- [[size_t_47]] - `references` [EXTRACTED]
- [[uint32_t_74]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_293
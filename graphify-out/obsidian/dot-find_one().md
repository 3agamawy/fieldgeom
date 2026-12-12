---
source_file: "src/compile/formula.cpp"
type: "code"
community: "Community 293"
location: "L162"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_293
---

# .find_one()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[formula.cpp]] · [src/compile/formula.cpp:162](vscode://file/C:/Users/3agamawy/fieldgeom/src/compile/formula.cpp:162)

```cpp
  // A shape that is not used yet, at (x, y, z) in the frame of `in`, whose own z goes along axis
  // `axis` of it, with these sizes.
  std::size_t find_one(const Shape& in, std::uint32_t kind, double x, double y, double z, int axis,
                       double k0, double k1) const {
    const double size = size_of(in) + k0 + k1;
    for (std::size_t i = 0; i < group_.size(); ++i) {
      const Shape& c = group_[i].shape;
      if (is(i, kind) && std::fabs(c.k[0] - k0) <= kSame * size &&
          (kind == 1 || std::fabs(c.k[1] - k1) <= kSame * size) && at(in, c, x, y, z, size) &&
          (kind == 1 || std::fabs(along(c, 2, in, axis)) >= 1.0 - 1e-15)) {
        return i;
      }
    }
    return group_.size();
  }
```
<!-- context:end -->

## Connections
- [[dot-along()_2]] - `calls` [EXTRACTED]
- [[dot-at()_4]] - `calls` [EXTRACTED]
- [[dot-corners()_2]] - `calls` [EXTRACTED]
- [[dot-is()_1]] - `calls` [EXTRACTED]
- [[dot-rounded()]] - `calls` [EXTRACTED]
- [[dot-size_of()]] - `calls` [EXTRACTED]
- [[Plates]] - `method` [EXTRACTED]
- [[Shape_18]] - `references` [EXTRACTED]
- [[size_t_47]] - `references` [EXTRACTED]
- [[uint32_t_74]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_293
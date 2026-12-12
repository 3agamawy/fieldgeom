---
source_file: "src/compile/formula.cpp"
type: "code"
community: "Community 293"
location: "L195"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_293
---

# .crossed()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[formula.cpp]] · [src/compile/formula.cpp:195](vscode://file/C:/Users/3agamawy/fieldgeom/src/compile/formula.cpp:195)

```cpp
  bool crossed(std::size_t i, std::size_t j, int up, Plate& p) {
    if (!is(j, 2)) return false;
    int axis[3];
    const Shape a = turned(group_[i].shape, up, axis);
    const Shape b = turned(group_[j].shape, up, axis);
    const double size = size_of(a);
    if (!at(a, b, 0.0, 0.0, 0.0, size) || !same_turn(a, b)) return false;
    const bool first = a.k[0] > b.k[0];  // is the one that is long in x
    const Shape& wide = first ? a : b;
    const Shape& deep = first ? b : a;
    const double r = wide.k[0] - deep.k[0];
    if (r <= kSame * size || std::fabs(deep.k[1] - wide.k[1] - r) > kSame * size ||
        std::fabs(a.k[2] - b.k[2]) > kSame * size) {
      return false;
    }
    p.shape = a;
    p.shape.k[0] = deep.k[0];
    p.shape.k[1] = wide.k[1];
    p.shape.k[3] = r;
    std::size_t found[4];
    if (!corners(p.shape, 3, 0.0, r, a.k[2], found)) return false;
    use(found, 6, p);
    const std::uint32_t w = group_[first ? i : j].leaf;
    const std::uint32_t d = group_[first ? j : i].leaf;
    for (int high = 0; high < 2; ++high) {
      const auto h = static_cast<std::size_t>(high);
      p.faces[h] = {w, face(axis, 2, high)};
      p.faces[2 + h] = {w, face(axis, 0, high)};
      p.faces[4 + h] = {d, face(axis, 1, high)};
    }
    group_[i].used = group_[j].used = true;
    return true;
  }
```
<!-- context:end -->

## Connections
- [[dot-at()_4]] - `calls` [EXTRACTED]
- [[dot-corners()_2]] - `calls` [EXTRACTED]
- [[dot-face()_1]] - `calls` [EXTRACTED]
- [[dot-find()_6]] - `calls` [EXTRACTED]
- [[dot-is()_1]] - `calls` [EXTRACTED]
- [[dot-same_turn()]] - `calls` [EXTRACTED]
- [[dot-size_of()]] - `calls` [EXTRACTED]
- [[dot-turned()]] - `calls` [EXTRACTED]
- [[dot-use()_4]] - `calls` [EXTRACTED]
- [[Plate]] - `references` [EXTRACTED]
- [[Plates]] - `method` [EXTRACTED]
- [[size_t_47]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_293
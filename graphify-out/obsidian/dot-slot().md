---
source_file: "src/compile/formula.cpp"
type: "code"
community: "Community 293"
location: "L229"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_293
---

# .slot()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[formula.cpp]] · [src/compile/formula.cpp:229](vscode://file/C:/Users/3agamawy/fieldgeom/src/compile/formula.cpp:229)

```cpp
  bool slot(std::size_t i, int up, Plate& p) {
    int axis[3];
    const Shape b = turned(group_[i].shape, up, axis);
    for (const int across : {1, 0}) {
      p.shape = b;
      p.shape.k[across] = 0.0;
      p.shape.k[3] = b.k[across];
      std::size_t found[4];
      if (!corners(p.shape, 3, 0.0, b.k[across], b.k[2], found)) continue;
      use(found, 6, p);
      for (int high = 0; high < 2; ++high) {
        const auto h = static_cast<std::size_t>(high);
        const std::uint32_t leaf = group_[i].leaf;
        p.faces[h] = {leaf, face(axis, 2, high)};
        p.faces[2 + h] = {leaf, face(axis, 0, high)};
        p.faces[4 + h] = {leaf, face(axis, 1, high)};
      }
      group_[i].used = true;
      return true;
    }
    return false;
  }
```
<!-- context:end -->

## Connections
- [[dot-corners()_2]] - `calls` [EXTRACTED]
- [[dot-face()_1]] - `calls` [EXTRACTED]
- [[dot-find()_6]] - `calls` [EXTRACTED]
- [[dot-turned()]] - `calls` [EXTRACTED]
- [[dot-use()_4]] - `calls` [EXTRACTED]
- [[Plate]] - `references` [EXTRACTED]
- [[Plates]] - `method` [EXTRACTED]
- [[size_t_47]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_293
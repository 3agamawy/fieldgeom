---
source_file: "src/compile/formula.cpp"
type: "code"
community: "Community 146"
location: "L259"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_146
---

# .deepen()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[formula.cpp]] · [src/compile/formula.cpp:259](vscode://file/C:/Users/3agamawy/fieldgeom/src/compile/formula.cpp:259)

```cpp
  // Makes `p` deeper, with a round edge, if the smaller plate and what is between them are there.
  bool deepen(Plate& p, std::vector<Plate>& plates) {
    for (Plate& inner : plates) {
      const Shape& in = inner.shape;
      if (&inner != &p && !inner.faces.empty() && in.round == 0.0 && same_turn(p.shape, in) &&
          same(p.shape.k[0], in.k[0], p.shape) && same(p.shape.k[1], in.k[1], p.shape) &&
          rounded(p, in, in.k[3], inner.faces[0], inner.faces[1])) {
        inner.faces.clear();
        return true;
      }
    }
    for (std::size_t i = 0; i < group_.size(); ++i) {
      const Shape& s = group_[i].shape;
      if (is(i, 2)) {  // edge and corners have the same radius
        for (int up = 0; up < 3; ++up) {
          int axis[3];
          const Shape in = turned(s, up, axis);
          const std::uint32_t leaf = group_[i].leaf;
          if (same_turn(p.shape, in) && same(p.shape.k[0], in.k[0], p.shape) &&
              same(p.shape.k[1], in.k[1], p.shape) &&
              rounded(p, in, 0.0, {leaf, face(axis, 2, 0)}, {leaf, face(axis, 2, 1)})) {
            group_[i].used = true;
            return true;
          }
        }
      } else if (is(i, 3) && p.shape.k[0] == 0.0 && p.shape.k[1] == 0.0 &&
                 std::fabs(along(p.shape, 2, s, 2)) >= 1.0 - 1e-15) {
        Shape in = p.shape;
        std::copy_n(s.at, 3, in.at);
        in.k[2] = s.k[1];
        const bool along_z = along(p.shape, 2, s, 2) > 0.0;
        const std::uint32_t leaf = group_[i].leaf;
        if (rounded(p, in, s.k[0], {leaf, along_z ? 1U : 2U}, {leaf, along_z ? 2U : 1U})) {
          group_[i].used = true;
          return true;
        }
      }
    }
    return false;
  }
```
<!-- context:end -->

## Connections
- [[dot-along()_2]] - `calls` [EXTRACTED]
- [[dot-face()_1]] - `calls` [EXTRACTED]
- [[dot-find()_6]] - `calls` [EXTRACTED]
- [[dot-is()_1]] - `calls` [EXTRACTED]
- [[dot-rounded()]] - `calls` [EXTRACTED]
- [[dot-same()]] - `calls` [EXTRACTED]
- [[dot-same_turn()]] - `calls` [EXTRACTED]
- [[dot-turned()]] - `calls` [EXTRACTED]
- [[Plate]] - `references` [EXTRACTED]
- [[Plates]] - `method` [EXTRACTED]
- [[vector_24]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_146
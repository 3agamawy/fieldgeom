---
source_file: "src/compile/formula.cpp"
type: "code"
community: "Community 293"
location: "L302"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_293
---

# .rounded()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[formula.cpp]] · [src/compile/formula.cpp:302](vscode://file/C:/Users/3agamawy/fieldgeom/src/compile/formula.cpp:302)

```cpp
  // `in`: the deeper plate, with corners of radius r. `low` and `high`: the faces at its ends.
  bool rounded(Plate& p, const Shape& in, double r, Formula::From low, Formula::From high) {
    const Shape& s = p.shape;
    const double size = size_of(s);
    const double e = s.k[3] - r;
    if (e <= kSame * size || s.k[2] * 2.0 < e ||
        std::fabs(in.k[2] - s.k[2] - 0.5 * e) > kSame * size) {
      return false;
    }
    const bool down = at(s, in, 0.0, 0.0, -0.5 * e, size);
    if (!down && !at(s, in, 0.0, 0.0, 0.5 * e, size)) return false;
    const double z = down ? -s.k[2] : s.k[2];
    std::size_t corner[4];
    if (r > kSame * size ? !corners(s, 6, z, r, e, corner) : !corners(s, 1, z, e, 0.0, corner)) {
      return false;
    }
    std::size_t side[4] = {corner[0], corner[0], corner[0], corner[0]};
    for (int i = 0; i < 4; ++i) {  // -x +x -y +y
      const int along_axis = i < 2 ? 1 : 0;
      const double half = s.k[along_axis];
      const double out = ((i & 1) != 0 ? 1.0 : -1.0) * (s.k[1 - along_axis] + r);
      if (half <= kSame * size) continue;
      side[i] = find_one(s, 3, i < 2 ? out : 0.0, i < 2 ? 0.0 : out, z, along_axis, e, half);
      if (side[i] == group_.size()) return false;
    }
    use(side, 10, p);
    use(corner, 14, p);
    p.faces[0] = down ? low : high;
    p.shape.round = e;
    std::copy_n(in.at, 3, p.shape.at);
    p.shape.k[2] = in.k[2];
    if (!down) {  // the round edge is at the low end: turn it over, about its x
      p.faces[1] = low;
      for (int j = 0; j < 3; ++j) {
        p.shape.turn[1][j] = -p.shape.turn[1][j];
        p.shape.turn[2][j] = -p.shape.turn[2][j];
      }
      std::swap(p.faces[4], p.faces[5]);
      std::swap(p.faces[12], p.faces[13]);
      for (const std::size_t c : {6U, 7U, 14U, 15U}) std::swap(p.faces[c], p.faces[c + 2]);
    }
    return true;
  }
```
<!-- context:end -->

## Connections
- [[dot-at()_4]] - `calls` [EXTRACTED]
- [[dot-corners()_2]] - `calls` [EXTRACTED]
- [[dot-deepen()]] - `calls` [EXTRACTED]
- [[dot-find_one()]] - `calls` [EXTRACTED]
- [[dot-size_of()]] - `calls` [EXTRACTED]
- [[dot-use()_4]] - `calls` [EXTRACTED]
- [[From]] - `references` [EXTRACTED]
- [[Plate]] - `references` [EXTRACTED]
- [[Plates]] - `method` [EXTRACTED]
- [[Shape_18]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_293
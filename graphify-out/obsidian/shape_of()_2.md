---
source_file: "src/compile/formula.cpp"
type: "code"
community: "Community 342"
location: "L23"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_342
---

# shape_of()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[formula.cpp]] · [src/compile/formula.cpp:23](vscode://file/C:/Users/3agamawy/fieldgeom/src/compile/formula.cpp:23)

```cpp
Shape shape_of(const Leaf& leaf) {
  Shape s;
  double scale = 1.0;
  if (!leaf.place.identity) {
    const IAffine& a = leaf.place.to_local;
    scale = leaf.place.stretch.mid();
    const double c[3] = {a.c.x.mid(), a.c.y.mid(), a.c.z.mid()};
    for (int i = 0; i < 3; ++i) {
      for (int j = 0; j < 3; ++j) {
        s.turn[i][j] = a.m[i][j].mid() * scale;
        s.at[j] -= s.turn[i][j] * c[i] * scale;
      }
    }
  }
  s.kind = static_cast<std::uint32_t>(leaf.kind);
  std::copy_n(leaf.params.begin(), 4, s.k);
  if (leaf.kind == LeafKind::Plane) {
    const double n = std::sqrt(s.k[0] * s.k[0] + s.k[1] * s.k[1] + s.k[2] * s.k[2]);
    for (int i = 0; i < 3; ++i) s.k[i] /= n;
    s.k[3] *= scale / n;
  } else {
    for (double& x : s.k) x *= scale;
  }
  return s;
}
```
<!-- context:end -->

## Connections
- [[dot-add()_10]] - `calls` [EXTRACTED]
- [[dot-join()_1]] - `calls` [EXTRACTED]
- [[dot-mid()_1]] - `calls` [INFERRED]
- [[Leaf_16]] - `references` [EXTRACTED]
- [[Shape_18]] - `references` [EXTRACTED]
- [[formula.cpp]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_342
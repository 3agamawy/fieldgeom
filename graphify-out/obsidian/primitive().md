---
source_file: "src/feature/edit.cpp"
type: "code"
community: "Community 172"
location: "L51"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_172
---

# primitive()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[edit.cpp]] · [src/feature/edit.cpp:51](vscode://file/C:/Users/3agamawy/fieldgeom/src/feature/edit.cpp:51)

```cpp
Node primitive(const Piece& p, std::string name) {
  Node n;
  n.name = std::move(name);
  const double height = norm(p.to - p.from);
  if (p.r_from == p.r_to) {
    n.kind = Kind::Cylinder;
    n.args = {Scalar{2.0 * p.r_from}, Scalar{height}};
  } else {
    n.kind = Kind::Cone;
    n.args = {Scalar{2.0 * p.r_from}, Scalar{2.0 * p.r_to}, Scalar{height}};
  }
  return n;
}
```
<!-- context:end -->

## Connections
- [[Node_7]] - `references` [EXTRACTED]
- [[Piece_5]] - `references` [EXTRACTED]
- [[edit.cpp]] - `contains` [EXTRACTED]
- [[norm()_2]] - `calls` [INFERRED]
- [[plan_edit()]] - `calls` [EXTRACTED]
- [[string_36]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_172
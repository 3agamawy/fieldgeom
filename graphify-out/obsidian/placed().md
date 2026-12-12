---
source_file: "src/feature/edit.cpp"
type: "code"
community: "Community 172"
location: "L65"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_172
---

# placed()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[edit.cpp]] · [src/feature/edit.cpp:65](vscode://file/C:/Users/3agamawy/fieldgeom/src/feature/edit.cpp:65)

```cpp
Node placed(const Piece& p, NodeId input) {
  const Frame3 f = frame_along(0.5 * (p.from + p.to), p.to - p.from);
  Node n;
  n.kind = Kind::Transform;
  n.inputs = {input};
  for (const Vec3& v : {f.origin, f.x, f.y, f.z}) {
    n.args.push_back(Scalar{v.x});
    n.args.push_back(Scalar{v.y});
    n.args.push_back(Scalar{v.z});
  }
  return n;
}
```
<!-- context:end -->

## Connections
- [[Node_7]] - `references` [EXTRACTED]
- [[NodeId]] - `references` [EXTRACTED]
- [[Piece_5]] - `references` [EXTRACTED]
- [[edit.cpp]] - `contains` [EXTRACTED]
- [[frame_along()]] - `calls` [EXTRACTED]
- [[plan_edit()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_172
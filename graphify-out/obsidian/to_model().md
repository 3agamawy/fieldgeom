---
source_file: "apps/service/face.cpp"
type: "code"
community: "Community 57"
location: "L53"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_57
---

# to_model()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[face.cpp]] · [apps/service/face.cpp:53](vscode://file/C:/Users/3agamawy/fieldgeom/apps/service/face.cpp:53)

```cpp
ToModel to_model(const api::Scene& scene, const eval::PatchId& p) {
  ToModel out;
  if (scene.program == nullptr) return out;
  for (const compile::Leaf& leaf : scene.program->leaves) {
    if (leaf.kind != compile::LeafKind::FaceSet || leaf.source.v != p.node() ||
        leaf.instance != p.instance()) {
      continue;
    }
    if (leaf.place.identity) return out;
    // own = M world + c, so world = inverse(M) (own - c).
    double m[3][3];
    for (int i = 0; i < 3; ++i) {
      for (int j = 0; j < 3; ++j) m[i][j] = leaf.place.to_local.m[i][j].mid();
    }
    const Vec3 c{leaf.place.to_local.c.x.mid(), leaf.place.to_local.c.y.mid(),
                 leaf.place.to_local.c.z.mid()};
    const double det = m[0][0] * (m[1][1] * m[2][2] - m[1][2] * m[2][1]) -
                       m[0][1] * (m[1][0] * m[2][2] - m[1][2] * m[2][0]) +
                       m[0][2] * (m[1][0] * m[2][1] - m[1][1] * m[2][0]);
    if (!(std::fabs(det) > 0.0)) return out;
    for (int i = 0; i < 3; ++i) {
      for (int j = 0; j < 3; ++j) {
        // The cofactor of (j, i), over the determinant.
        const int r0 = (j + 1) % 3, r1 = (j + 2) % 3, c0 = (i + 1) % 3, c1 = (i + 2) % 3;
        out.a[i][j] = (m[r0][c0] * m[r1][c1] - m[r0][c1] * m[r1][c0]) / det;
      }
    }
    out.identity = false;
    out.t = -1.0 * out.linear(c);
    out.scale = leaf.place.stretch.mid();
    return out;
  }
  return out;
}
```
<!-- context:end -->

## Connections
- [[dot-instance()]] - `calls` [INFERRED]
- [[dot-node()_1]] - `calls` [INFERRED]
- [[PatchId]] - `references` [EXTRACTED]
- [[Scene_35]] - `references` [EXTRACTED]
- [[ToModel]] - `references` [EXTRACTED]
- [[face.cpp]] - `contains` [EXTRACTED]
- [[face_json()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_57
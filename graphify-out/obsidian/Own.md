---
source_file: "src/query/curvature.cpp"
type: "code"
community: "Community 28"
location: "L32"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_28
---

# Own

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[querycurvature.cpp]] · [src/query/curvature.cpp:32](vscode://file/C:/Users/3agamawy/fieldgeom/src/query/curvature.cpp:32)

```cpp
// The own frame of a piece: own = m * world + c, and a length of the world is a length of the
// own frame times `stretch`.
struct Own {
  double m[3][3] = {{1.0, 0.0, 0.0}, {0.0, 1.0, 0.0}, {0.0, 0.0, 1.0}};
  Vec3 c;
  double stretch = 1.0;
  double g = 1.0;  // transpose(m) * m = g * identity, nearly

  explicit Own(const compile::Placement& place) {
    if (place.identity) return;
    for (int i = 0; i < 3; ++i) {
      for (int j = 0; j < 3; ++j) m[i][j] = place.to_local.m[i][j].mid();
    }
    c = place.to_local.c.mid();
    stretch = place.stretch.mid();
    g = place.g;
  }
  Vec3 linear(const Vec3& v) const {
    return {m[0][0] * v.x + m[0][1] * v.y + m[0][2] * v.z,
            m[1][0] * v.x + m[1][1] * v.y + m[1][2] * v.z,
            m[2][0] * v.x + m[2][1] * v.y + m[2][2] * v.z};
  }
  Vec3 transposed(const Vec3& v) const {
    return {m[0][0] * v.x + m[1][0] * v.y + m[2][0] * v.z,
            m[0][1] * v.x + m[1][1] * v.y + m[2][1] * v.z,
            m[0][2] * v.x + m[1][2] * v.y + m[2][2] * v.z};
  }
  Vec3 point(const Vec3& world) const { return linear(world) + c; }
  Vec3 point_back(const Vec3& own) const { return transposed(own - c) / g; }
  Vec3 way(const Vec3& world) const { return unit(linear(world)); }
  Vec3 way_back(const Vec3& own) const { return unit(transposed(own)); }
};
```
<!-- context:end -->

## Connections
- [[dot-Own()_1]] - `method` [EXTRACTED]
- [[dot-linear()_1]] - `method` [EXTRACTED]
- [[dot-point()_2]] - `method` [EXTRACTED]
- [[dot-point_back()]] - `method` [EXTRACTED]
- [[dot-transposed()]] - `method` [EXTRACTED]
- [[dot-way()_1]] - `method` [EXTRACTED]
- [[dot-way_back()]] - `method` [EXTRACTED]
- [[Vec3]] - `references` [EXTRACTED]
- [[c_9]] - `defines` [EXTRACTED]
- [[g_5]] - `defines` [EXTRACTED]
- [[m_4]] - `defines` [EXTRACTED]
- [[querycurvature.cpp]] - `contains` [EXTRACTED]
- [[stretch_4]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_28
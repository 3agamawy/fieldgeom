---
source_file: "apps/service/face.cpp"
type: "code"
community: "Community 290"
location: "L32"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_290
---

# ToModel

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[face.cpp]] · [apps/service/face.cpp:32](vscode://file/C:/Users/3agamawy/fieldgeom/apps/service/face.cpp:32)

```cpp
// From the part's own frame to the model's: the inverse of the map that places the solid. A part
// placed by nothing keeps its numbers bit for bit.
struct ToModel {
  bool identity = true;
  double a[3][3] = {{1.0, 0.0, 0.0}, {0.0, 1.0, 0.0}, {0.0, 0.0, 1.0}};
  Vec3 t{};
  double scale = 1.0;  // a model length is an own length times this

  Vec3 linear(const Vec3& v) const {
    return {a[0][0] * v.x + a[0][1] * v.y + a[0][2] * v.z,
            a[1][0] * v.x + a[1][1] * v.y + a[1][2] * v.z,
            a[2][0] * v.x + a[2][1] * v.y + a[2][2] * v.z};
  }
  Vec3 point(const Vec3& p) const { return identity ? p : linear(p) + t; }
  Vec3 way(const Vec3& v) const {  // a direction, of length 1
    if (identity) return v;
    const Vec3 w = linear(v);
    const double l = norm(w);
    return l > 0.0 ? w / l : w;
  }
  double length(double l) const { return identity ? l : scale * l; }
};
```
<!-- context:end -->

## Connections
- [[dot-length()]] - `method` [EXTRACTED]
- [[dot-linear()]] - `method` [EXTRACTED]
- [[dot-point()_1]] - `method` [EXTRACTED]
- [[dot-way()]] - `method` [EXTRACTED]
- [[Vec3]] - `references` [EXTRACTED]
- [[a_7]] - `defines` [EXTRACTED]
- [[axis_json()]] - `references` [EXTRACTED]
- [[edge_json()]] - `references` [EXTRACTED]
- [[face.cpp]] - `contains` [EXTRACTED]
- [[identity_2]] - `defines` [EXTRACTED]
- [[scale_4]] - `defines` [EXTRACTED]
- [[surface_json()]] - `references` [EXTRACTED]
- [[t_7]] - `defines` [EXTRACTED]
- [[to_model()]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_290
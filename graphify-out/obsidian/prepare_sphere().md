---
source_file: "src/brep/face_set_build.cpp"
type: "code"
community: "Community 151"
location: "L538"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_151
---

# prepare_sphere()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[face_set_build.cpp]] · [src/brep/face_set_build.cpp:538](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/face_set_build.cpp:538)

```cpp
// Sphere: finds directions from the centre whose side of the face is certain.
bool prepare_sphere(const FaceSet::Data& d, PFace& f) {
  if (!round_edges(d, f)) {
    return false;
  }
  const Frame3& frame = f.g.frame;
  NearEdges work;
  for (int code = 0; code < 27; ++code) {
    const Vec3 way{static_cast<double>(code % 3 - 1), static_cast<double>(code / 3 % 3 - 1),
                   static_cast<double>(code / 9 - 1)};
    const double len = norm(way);
    if (!(len > 0.0)) {
      continue;
    }
    const Vec3 c = to_world(frame, (f.g.r / len) * way);
    const int side = side_by_nearest(d, f, c, 1e-3 * f.g.r, kInf, work);
    if (side != 0) {
      f.known.push_back({c, side > 0, 0});
    }
  }
  return !f.known.empty();
}
```
<!-- context:end -->

## Connections
- [[dot-run()_4]] - `calls` [EXTRACTED]
- [[Data_1]] - `references` [EXTRACTED]
- [[PFace]] - `references` [EXTRACTED]
- [[face_set_build.cpp]] - `contains` [EXTRACTED]
- [[norm()_3]] - `calls` [INFERRED]
- [[round_edges()]] - `calls` [EXTRACTED]
- [[side_by_nearest()]] - `calls` [EXTRACTED]
- [[to_world()]] - `calls` [INFERRED]

#graphify/code #graphify/EXTRACTED #community/Community_151
---
source_file: "src/query/curvature.cpp"
type: "code"
community: "Community 56"
location: "L94"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_56
---

# surface_of()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[querycurvature.cpp]] · [src/query/curvature.cpp:94](vscode://file/C:/Users/3agamawy/fieldgeom/src/query/curvature.cpp:94)

```cpp
// The surface of one face of a piece, in the piece's own frame (prim/primitive.h says how a piece
// lies there and how its faces are numbered).
brep::FaceSurface surface_of(const compile::Program& program, const compile::Leaf& leaf,
                             std::uint32_t face) {
  const prim::Params& k = leaf.params;
  const auto cap = [&](double h) {
    return face == 1 ? plane({0.0, 0.0, -h}, {0.0, 0.0, -1.0})
                     : plane({0.0, 0.0, h}, {0.0, 0.0, 1.0});
  };
  switch (leaf.kind) {
    case compile::LeafKind::Plane: {
      const Vec3 n{k[0], k[1], k[2]};
      const double l2 = dot(n, n);
      if (!(l2 > 0.0)) return no_surface("the plane has no normal");
      return plane(n * (k[3] / l2), n / std::sqrt(l2));
    }
    case compile::LeafKind::Sphere:
      return curved(brep::SurfaceKind::Sphere, {}, k[0]);
    case compile::LeafKind::Box: {
      if (face >= 6) return no_surface("a box has six faces");
      const double side = face % 2 == 1 ? 1.0 : -1.0;
      Vec3 origin;
      Vec3 normal;
      const std::uint32_t axis = face / 2;
      (axis == 0 ? origin.x : axis == 1 ? origin.y : origin.z) = side * k[axis];
      (axis == 0 ? normal.x : axis == 1 ? normal.y : normal.z) = side;
      return plane(origin, normal);
    }
    case compile::LeafKind::Cylinder:
      if (face == 0) return curved(brep::SurfaceKind::Cylinder, {}, k[0]);
      return face < 3 ? cap(k[1]) : no_surface("a cylinder has three faces");
    case compile::LeafKind::Capsule:
      if (face == 0) return curved(brep::SurfaceKind::Cylinder, {}, k[0]);
      if (face >= 3) return no_surface("a capsule has three faces");
      return curved(brep::SurfaceKind::Sphere, {0.0, 0.0, face == 1 ? -k[1] : k[1]}, k[0]);
    case compile::LeafKind::Cone:
      if (face == 0) {
        if (!(k[2] > 0.0)) return no_surface("the cone has no height");
        return curved(brep::SurfaceKind::Cone, {}, 0.5 * (k[0] + k[1]), 0.0,
                      (k[1] - k[0]) / (2.0 * k[2]));
      }
      return face < 3 ? cap(k[2]) : no_surface("a cone has three faces");
    case compile::LeafKind::Torus:
      return curved(brep::SurfaceKind::Torus, {}, k[1], k[0]);
    case compile::LeafKind::FaceSet:
      if (leaf.resource >= program.face_sets.size() ||
          program.face_sets[leaf.resource] == nullptr) {
        return no_surface("the solid is not loaded");
      }
      return brep::surface_of(*program.face_sets[leaf.resource], face);
    case compile::LeafKind::Revolve:
    case compile::LeafKind::Sweep:
      return no_surface("a turned or swept piece has no closed form");
  }
  return no_surface("the piece is of no known kind");
}
```
<!-- context:end -->

## Connections
- [[FaceSurface]] - `references` [EXTRACTED]
- [[Leaf_22]] - `references` [EXTRACTED]
- [[Program]] - `references` [EXTRACTED]
- [[curved()]] - `calls` [EXTRACTED]
- [[dot()_5]] - `calls` [INFERRED]
- [[face_geometry()]] - `calls` [EXTRACTED]
- [[no_surface()]] - `calls` [EXTRACTED]
- [[plane()_1]] - `calls` [EXTRACTED]
- [[querycurvature.cpp]] - `contains` [EXTRACTED]
- [[surface_of()_1]] - `calls` [EXTRACTED]
- [[uint32_t_97]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_56
---
source_file: "src/boundary/curves.cpp"
type: "code"
community: "Community 20"
location: "L550"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_20
---

# same()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[curves.cpp]] · [src/boundary/curves.cpp:550](vscode://file/C:/Users/3agamawy/fieldgeom/src/boundary/curves.cpp:550)

```cpp
bool same(const Carrier& a, const Carrier& b, double& sign) {
  sign = 1.0;
  if (a.kind != b.kind || std::fabs(a.r - b.r) > kSame || std::fabs(a.big - b.big) > kSame) {
    // A cone may be written from another height, with another radius there.
    if (a.kind != b.kind || a.kind != SurfaceKind::Cone) return false;
  }
  const Vec3 l = to_local(a.f, b.f.origin);
  switch (a.kind) {
    case SurfaceKind::Plane:
      sign = dot(a.f.z, b.f.z) < 0.0 ? -1.0 : 1.0;
      return parallel(a.f.z, b.f.z) && std::fabs(l.z) < kSame;
    case SurfaceKind::Cylinder:
      return parallel(a.f.z, b.f.z) && ring(l) < kSame;
    case SurfaceKind::Cone:
      return parallel(a.f.z, b.f.z) && dot(a.f.z, b.f.z) > 0.0 && ring(l) < kSame &&
             std::fabs(a.k - b.k) < kSame && std::fabs(a.r + a.k * l.z - b.r) < kSame;
    case SurfaceKind::Sphere:
      return norm(l) < kSame;
    default:
      return norm(l) < kSame && parallel(a.f.z, b.f.z);
  }
}
```
<!-- context:end -->

## Connections
- [[dot-side()]] - `calls` [INFERRED]
- [[Carrier]] - `references` [EXTRACTED]
- [[curves.cpp]] - `contains` [EXTRACTED]
- [[dot()_5]] - `calls` [INFERRED]
- [[norm()_2]] - `calls` [INFERRED]
- [[parallel()]] - `calls` [EXTRACTED]
- [[ring()]] - `calls` [EXTRACTED]
- [[to_local_1]] - `calls` [INFERRED]

#graphify/code #graphify/EXTRACTED #community/Community_20
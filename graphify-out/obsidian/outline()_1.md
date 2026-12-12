---
source_file: "src/boundary/curves.cpp"
type: "code"
community: "Community 20"
location: "L46"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_20
---

# outline()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[curves.cpp]] · [src/boundary/curves.cpp:46](vscode://file/C:/Users/3agamawy/fieldgeom/src/boundary/curves.cpp:46)

```cpp
bool outline(const Carrier& c, const Frame3& axis, Outline& out) {
  const Vec3 l = to_local(axis, c.f.origin);
  out = Outline{};
  out.z = l.z;
  if (c.kind == SurfaceKind::Plane) {
    out.dp = 1.0;
    return parallel(c.f.z, axis.z);
  }
  if (ring(l) > kSame || (c.kind != SurfaceKind::Sphere && !parallel(c.f.z, axis.z))) {
    return false;
  }
  if (c.kind == SurfaceKind::Sphere || c.kind == SurfaceKind::Torus) {
    out.round = true;
    out.p = c.big;
    out.r = c.r;
    return true;
  }
  const double len = std::sqrt(1.0 + c.k * c.k);  // a cylinder is a cone that does not grow
  out.p = c.r;
  out.dp = c.k / len;
  out.dz = (dot(c.f.z, axis.z) > 0.0 ? 1.0 : -1.0) / len;
  return true;
}
```
<!-- context:end -->

## Connections
- [[Carrier]] - `references` [EXTRACTED]
- [[Frame3]] - `references` [EXTRACTED]
- [[Outline]] - `references` [EXTRACTED]
- [[curves.cpp]] - `contains` [EXTRACTED]
- [[dot()_5]] - `calls` [INFERRED]
- [[meet()_1]] - `calls` [EXTRACTED]
- [[parallel()]] - `calls` [EXTRACTED]
- [[ring()]] - `calls` [EXTRACTED]
- [[to_local]] - `calls` [INFERRED]

#graphify/code #graphify/EXTRACTED #community/Community_20
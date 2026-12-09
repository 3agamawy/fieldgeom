---
source_file: "src/boundary/curves.cpp"
type: "code"
community: "Community 74"
location: "L537"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_74
---

# roundness()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[curves.cpp]] · [src/boundary/curves.cpp:537](vscode://file/C:/Users/3agamawy/fieldgeom/src/boundary/curves.cpp:537)

```cpp
double roundness(const Carrier& c, const Vec3& p) {
  switch (c.kind) {
    case SurfaceKind::Plane:
      return kFar;
    case SurfaceKind::Cone:
      return std::max(ring(to_local(c.f, p)) * std::sqrt(1.0 + c.k * c.k), 1e-4);
    case SurfaceKind::Torus:
      return std::min(c.r, c.big - c.r);
    default:
      return c.r;
  }
}
```
<!-- context:end -->

## Connections
- [[dot-hold_against_the_formula()]] - `calls` [INFERRED]
- [[dot-stretch()]] - `calls` [INFERRED]
- [[Carrier]] - `references` [EXTRACTED]
- [[Vec3]] - `references` [EXTRACTED]
- [[crossings()_1]] - `calls` [EXTRACTED]
- [[curves.cpp]] - `contains` [EXTRACTED]
- [[fit()]] - `calls` [EXTRACTED]
- [[follow()_1]] - `calls` [EXTRACTED]
- [[followed()]] - `calls` [EXTRACTED]
- [[ring()]] - `calls` [EXTRACTED]
- [[to_local_1]] - `calls` [INFERRED]
- [[touching_point()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_74
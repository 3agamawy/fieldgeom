---
source_file: "bench/surface_paths.cpp"
type: "code"
community: "Community 374"
location: "L74"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_374
---

# plane_of()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[surface_paths.cpp]] · [bench/surface_paths.cpp:74](vscode://file/C:/Users/3agamawy/fieldgeom/bench/surface_paths.cpp:74)

```cpp
Plane plane_of(const view::Camera& c) {
  const view::Ray a = view::ray(c, 0.5, 0.5);
  const view::Ray b = view::ray(c, 1.5, 0.5);
  const view::Ray d = view::ray(c, 0.5, 1.5);
  return {a.origin, b.origin - a.origin, d.origin - a.origin, a.way, norm(b.origin - a.origin)};
}
```
<!-- context:end -->

## Connections
- [[dot-compare()]] - `calls` [EXTRACTED]
- [[Camera_6]] - `references` [EXTRACTED]
- [[Plane]] - `references` [EXTRACTED]
- [[drawn()]] - `calls` [EXTRACTED]
- [[norm()_2]] - `calls` [INFERRED]
- [[plate()_1]] - `calls` [EXTRACTED]
- [[spring()]] - `calls` [EXTRACTED]
- [[surface_paths.cpp]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_374
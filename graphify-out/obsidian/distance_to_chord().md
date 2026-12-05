---
source_file: "src/brep/tessellate.cpp"
type: "code"
community: "Edge Tessellation"
location: "L23"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Edge_Tessellation
---

# distance_to_chord()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[tessellate.cpp]] · [src/brep/tessellate.cpp:23](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/tessellate.cpp:23)

```cpp
double distance_to_chord(Vec3 p, Vec3 a, Vec3 b) {
  const Vec3 d = b - a;
  const double len2 = dot(d, d);
  const double s = len2 > 0.0 ? std::clamp(dot(p - a, d) / len2, 0.0, 1.0) : 0.0;
  return norm(p - (a + s * d));
}
```
<!-- context:end -->

## Connections
- [[Vec3]] - `references` [EXTRACTED]
- [[cut()]] - `calls` [EXTRACTED]
- [[dot()_1]] - `calls` [INFERRED]
- [[norm()_1]] - `calls` [INFERRED]
- [[tessellate.cpp]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Edge_Tessellation
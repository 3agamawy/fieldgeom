---
source_file: "src/brep/trim.cpp"
type: "code"
community: "Assembly Reader"
location: "L28"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Assembly_Reader
---

# on_path()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[trim.cpp]] · [src/brep/trim.cpp:28](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/trim.cpp:28)

```cpp
// Is a point of the path's plane, and of the surface, on the path itself?
Tri on_path(const Path& p, const IVec3& x) {
  switch (p.kind) {
    case Path::Kind::Ray:
      return positive(dot(x - p.q, p.d));
    case Path::Kind::Ruling:
      // The plane cuts the surface along two straight lines. The path is on the nearer one.
      return both(positive(dot(x - p.o, p.u)), positive(dot(x - p.q, p.d)));
    default: {
      const IVec3 v = x - p.o;
      return both(positive(dot(p.m, cross(p.d, v))), positive(dot(p.m, cross(v, p.u))));
    }
  }
}
```
<!-- context:end -->

## Connections
- [[IVec3]] - `references` [EXTRACTED]
- [[Path]] - `references` [EXTRACTED]
- [[Tri]] - `references` [EXTRACTED]
- [[both()]] - `calls` [INFERRED]
- [[cross()_1]] - `calls` [INFERRED]
- [[cross_edge()]] - `calls` [EXTRACTED]
- [[dot()_1]] - `calls` [INFERRED]
- [[positive()]] - `calls` [INFERRED]
- [[trim.cpp]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Assembly_Reader
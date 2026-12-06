---
source_file: "src/brep/trim.cpp"
type: "code"
community: "Fixture Solid Builders"
location: "L215"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Fixture_Solid_Builders
---

# in_plane()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[trim.cpp]] · [src/brep/trim.cpp:215](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/trim.cpp:215)

```cpp
// A straight ray in the plane. The face is bounded, so far out the ray is outside it.
Tri in_plane(const FaceSet::Data& d, const PFace& f, const IVec3& q) {
  const IVec3 x(f.g.frame.x);
  const IVec3 y(f.g.frame.y);
  Path path;
  path.kind = Path::Kind::Ray;
  path.q = q;
  path.a = q;
  for (const auto& t : kTurn) {
    path.d = Interval(t[0]) * x + Interval(t[1]) * y;
    path.m = Interval(t[0]) * y - Interval(t[1]) * x;
    const Tri r = odd(d, f, path);
    if (r != Tri::Maybe) {
      return r;
    }
  }
  return Tri::Maybe;
}
```
<!-- context:end -->

## Connections
- [[Data_1]] - `references` [EXTRACTED]
- [[IVec3]] - `references` [EXTRACTED]
- [[PFace]] - `references` [EXTRACTED]
- [[Tri]] - `references` [EXTRACTED]
- [[in_trim()]] - `calls` [EXTRACTED]
- [[odd()]] - `calls` [EXTRACTED]
- [[trim.cpp]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Fixture_Solid_Builders
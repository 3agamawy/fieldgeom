---
source_file: "src/brep/trim.cpp"
type: "code"
community: "Fixture Solid Builders"
location: "L274"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Fixture_Solid_Builders
---

# in_sphere()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[trim.cpp]] · [src/brep/trim.cpp:274](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/trim.cpp:274)

```cpp
// An arc of a great circle from the point to a place whose side is known. A sphere has no far
// end to count from, so the known places are found when the solid is prepared.
Tri in_sphere(const FaceSet::Data& d, const PFace& f, const IVec3& q) {
  Path path;
  path.kind = Path::Kind::Arc;
  path.q = q;
  path.o = IVec3(f.g.frame.origin);
  path.a = path.o;
  path.d = q - path.o;
  const double r2 = f.g.r * f.g.r;
  for (const KnownPoint& known : f.known) {
    path.u = IVec3(known.point) - path.o;
    const IVec3 n = cross(path.d, path.u);
    // Neither next to the known place nor opposite it: there the arc has no plane to lie in.
    if (!(sqr_norm(n).lo() >= 0.02 * r2 * r2) || !direction(n, path.m)) {
      continue;
    }
    const Tri r = odd(d, f, path);
    if (r != Tri::Maybe) {
      return ((r == Tri::Yes) != known.inside) ? Tri::Yes : Tri::No;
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
- [[cross()]] - `calls` [INFERRED]
- [[direction()]] - `calls` [INFERRED]
- [[in_trim()]] - `calls` [EXTRACTED]
- [[odd()]] - `calls` [EXTRACTED]
- [[sqr_norm()]] - `calls` [INFERRED]
- [[trim.cpp]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Fixture_Solid_Builders
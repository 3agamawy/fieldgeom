---
source_file: "src/compile/compile.cpp"
type: "code"
community: "Community 27"
location: "L88"
tags:
  - graphify/code
  - graphify/INFERRED
  - community/Community_27
---

# to_world()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[compile.cpp]] · [src/compile/compile.cpp:88](vscode://file/C:/Users/3agamawy/fieldgeom/src/compile/compile.cpp:88)

```cpp
// A point of a leaf's own frame, in world coordinates: the solution x of M x + c = q. With
// transpose(M) M = g (I + E), x is transpose(M) (q - c) / g, off by at most `back` times its
// length.
IVec3 to_world(const Placement& place, const IVec3& q) {
  if (place.identity) {
    return q;
  }
  const IVec3 y = place.to_local.transposed(q - place.to_local.c);
  const Interval g(place.g);
  const IVec3 x{y.x / g, y.y / g, y.z / g};
  return inflate(x, (Interval(place.back) * norm(y) / g).hi());
}
```
<!-- context:end -->

## Connections
- [[dot-transposed()_1]] - `calls` [INFERRED]
- [[dot-world_box()]] - `calls` [EXTRACTED]
- [[IVec3]] - `references` [EXTRACTED]
- [[Placement_3]] - `references` [EXTRACTED]
- [[TEST()_21]] - `calls` [INFERRED]
- [[compare()_1]] - `calls` [INFERRED]
- [[compile.cpp]] - `contains` [EXTRACTED]
- [[inflate()]] - `calls` [INFERRED]
- [[inside()]] - `calls` [INFERRED]
- [[leaf_eval()]] - `calls` [EXTRACTED]
- [[norm()_2]] - `calls` [INFERRED]
- [[prepare_sphere()]] - `calls` [INFERRED]
- [[prepare_torus_rings()]] - `calls` [INFERRED]

#graphify/code #graphify/INFERRED #community/Community_27
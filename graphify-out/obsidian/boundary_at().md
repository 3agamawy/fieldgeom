---
source_file: "src/brep/face_set.cpp"
type: "code"
community: "Community 17"
location: "L350"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_17
---

# boundary_at()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[face_set.cpp]] · [src/brep/face_set.cpp:350](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/face_set.cpp:350)

```cpp
// Looks for a place next to q, the place of the surface nearest to p, that is on the other side of
// the solid's boundary than p. Where there is one, the boundary is no farther from p than it is:
// `way` is that distance.
bool boundary_at(const FaceSet::Data& d, Scratch& s, const Vec3& p, const Vec3& q, bool inside,
                 double& way) {
  const double off = beside(d);
  for (int k = 0; k < 13; ++k) {
    // Straight on from p first.
    const Vec3 to = k == 0 ? (q - p) / norm(q - p) : (k % 2 == 1 ? 1.0 : -1.0) * kRays[(k - 1) / 2];
    const Vec3 x = q + off * to;
    int around = 0;
    if (follow_ray(d, s, x, true, around) && (d.flip * around > 0.0) != inside) {
      way = norm(x - p) * (1.0 + 1e-14);
      return true;
    }
  }
  return false;
}
```
<!-- context:end -->

## Connections
- [[Data_1]] - `references` [EXTRACTED]
- [[FaceSeteval()]] - `calls` [EXTRACTED]
- [[Scratch_1]] - `references` [EXTRACTED]
- [[Vec3]] - `references` [EXTRACTED]
- [[beside()_1]] - `calls` [EXTRACTED]
- [[face_set.cpp]] - `contains` [EXTRACTED]
- [[follow_ray()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_17
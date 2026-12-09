---
source_file: "src/brep/face_set.cpp"
type: "code"
community: "Community 17"
location: "L333"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_17
---

# by_rays()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[face_set.cpp]] · [src/brep/face_set.cpp:333](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/face_set.cpp:333)

```cpp
// Inside or outside, as a ray says. Where the surface passes through itself a point is inside when
// the surface goes around it at least once, the right way round.
Tri by_rays(const FaceSet::Data& d, Scratch& s, const Vec3& p) {
  int count = 0;
  if (!follow_ray(d, s, p, d.info.crossing, count)) {
    return Tri::Maybe;
  }
  if (!d.info.crossing) {
    return (count & 1) != 0 ? Tri::Yes : Tri::No;
  }
  count = d.flip > 0.0 ? count : -count;
  return count > 0 ? Tri::Yes : (count == 0 ? Tri::No : Tri::Maybe);
}
```
<!-- context:end -->

## Connections
- [[A6 inside or outside by rays in a file with large gaps a known limit, not a question for the user]] - `conceptually_related_to` [INFERRED]
- [[A7 a closed shell that is not the boundary of a solid (faces cross or overlap) is still answered as certified a known gap, found in three files of the BenchCAD edit set]] - `conceptually_related_to` [INFERRED]
- [[Data_1]] - `references` [EXTRACTED]
- [[F6 inside or outside by rays six fixed directions; a ray is given up within 4 x tau of a face's edges]] - `rationale_for` [INFERRED]
- [[FaceSeteval()]] - `calls` [EXTRACTED]
- [[FaceSetinside_by_rays()]] - `calls` [EXTRACTED]
- [[Scratch_1]] - `references` [EXTRACTED]
- [[Tri]] - `references` [EXTRACTED]
- [[Vec3]] - `references` [EXTRACTED]
- [[face_set.cpp]] - `contains` [EXTRACTED]
- [[follow_ray()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_17
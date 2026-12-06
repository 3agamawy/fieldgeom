---
source_file: "src/brep/face_set.cpp"
type: "code"
community: "B-rep Topology Types"
location: "L164"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/B-rep_Topology_Types
---

# by_rays()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[face_set.cpp]] · [src/brep/face_set.cpp:164](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/face_set.cpp:164)

```cpp
// Inside or outside by the number of times a ray from p passes through the surface. A ray that
// touches a surface, or passes too close to the boundary of a face to tell which face it went
// through, is given up and the next direction is tried.
Tri by_rays(const FaceSet::Data& d, Scratch& s, const Vec3& p) {
  if (d.info.unbounded != 0 || !d.info.closed) {
    return Tri::Maybe;
  }
  const double pad = 1e-9 * (1.0 + d.reach);
  const double margin = 4.0 * d.info.tolerance;
  for (const Vec3& way : kRays) {
    int count = 0;
    bool ok = true;
    for (std::size_t index = 0; index < d.faces.size() && ok; ++index) {
      const PFace& f = d.faces[index];
      if (!ray_may_meet(f.box, p, way, pad + margin)) {
        continue;
      }
      bool starts_on = false;
      if (!f.exact || !ray_hits(f.g, p, way, s.ray, &starts_on)) {
        ok = false;
        break;
      }
      if (starts_on) {
        // p lies on this face's surface. Beside the face that is no crossing. On the face, p
        // is on the solid's own surface and has no side to find.
        const Foot here = foot(f.g, p);
        if (!(here.distance.lo() > 0.0) && in_trim(d, f, here.point) != Tri::No) {
          return Tri::Maybe;
        }
      }
      for (const Interval& t : s.ray) {
        const IVec3 x = IVec3(p) + t * IVec3(way);
        const Tri in = in_trim(d, f, x);
        if (in == Tri::Maybe) {
          ok = false;
          break;
        }
        // Two faces of a file with gaps may disagree about where their common edge runs: a ray
        // that passes that close to it may go through both of them or through neither. So the
        // ray is given up beside the face as well as on it.
        if (margin > 0.0) {
          const Vec3 at = x.mid();
          for (const TrimUse& use : f.trim) {
            if (nearest_on(d.edges[use.edge].st, at).distance.lo() <= margin) {
              ok = false;
              break;
            }
          }
          if (!ok) {
            break;
          }
        }
        count += in == Tri::Yes ? 1 : 0;
      }
    }
    if (ok) {
      return (count & 1) != 0 ? Tri::Yes : Tri::No;
    }
  }
  return Tri::Maybe;
}
```
<!-- context:end -->

## Connections
- [[dot-lo()]] - `calls` [INFERRED]
- [[dot-mid()]] - `calls` [INFERRED]
- [[A6 inside or outside by rays in a file with large gaps a known limit, not a question for the user]] - `conceptually_related_to` [INFERRED]
- [[A7 a closed shell that is not the boundary of a solid (faces cross or overlap) is still answered as certified a known gap, found in three files of the BenchCAD edit set]] - `conceptually_related_to` [INFERRED]
- [[Data_1]] - `references` [EXTRACTED]
- [[F6 inside or outside by rays six fixed directions; a ray is given up within 4 x tau of a face's edges]] - `rationale_for` [INFERRED]
- [[FaceSeteval()]] - `calls` [EXTRACTED]
- [[FaceSetinside_by_rays()]] - `calls` [EXTRACTED]
- [[Scratch_2]] - `references` [EXTRACTED]
- [[Tri]] - `references` [EXTRACTED]
- [[Vec3]] - `references` [EXTRACTED]
- [[face_set.cpp]] - `contains` [EXTRACTED]
- [[foot_3]] - `calls` [EXTRACTED]
- [[nearest_on()]] - `calls` [INFERRED]
- [[ray_hits()]] - `calls` [INFERRED]
- [[ray_may_meet()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/B-rep_Topology_Types
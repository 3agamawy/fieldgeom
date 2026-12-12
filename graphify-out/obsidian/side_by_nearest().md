---
source_file: "src/brep/face_set_build.cpp"
type: "code"
community: "Community 151"
location: "L465"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_151
---

# side_by_nearest()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[face_set_build.cpp]] · [src/brep/face_set_build.cpp:465](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/face_set_build.cpp:465)

```cpp
// Is the point c of the face's surface inside the face (+1) or outside it (-1)? Told by the
// boundary point nearest to c. The piece of the surface nearer to c than that point is free of
// boundary and touches the boundary there, so c is on the same side of that edge as its
// neighbourhood: inside when that is the edge's left. On a sphere this holds at any distance.
// On a torus it holds while the piece is in one part, which it is below the distance at which a
// ball can touch the torus in two places: the smaller of the tube's radius and the hole's. (My
// own argument.) 0: cannot tell, or the nearest boundary point is not between `least` and `most`
// away. `at` and `left` receive that point and the way to the edge's left there, also when c is
// so near the edge that its side cannot be told.
int side_by_nearest(const FaceSet::Data& d, const PFace& f, const Vec3& c, double least,
                    double most, NearEdges& work, IVec3* at = nullptr, IVec3* left = nullptr) {
  work.near.resize(f.trim.size());
  work.ways.resize(f.trim.size());
  double lo = kInf;
  double hi = kInf;
  for (std::size_t i = 0; i < f.trim.size(); ++i) {
    const PEdge& e = d.edges[f.trim[i].edge];
    work.near[i] = e.pieces == kNoIndex ? nearest_on(e.st, c)
                                        : nearest_on(d.curves[e.pieces], c, &work.ways[i]);
    lo = std::min(lo, work.near[i].distance.lo());
    hi = std::min(hi, work.near[i].distance.hi());
  }
  if (!(lo >= least) || !(hi < most)) {
    return 0;
  }
  int side = 0;
  for (std::size_t i = 0; i < f.trim.size(); ++i) {
    if (work.near[i].distance.lo() > hi) {
      continue;
    }
    const PEdge& e = d.edges[f.trim[i].edge];
    const IVec3& x = work.near[i].point;
    IVec3 n;
    if (work.near[i].where != kInside || !normal_at(f.g, x, n)) {
      return 0;
    }
    IVec3 grows;
    if (e.pieces != kNoIndex) {
      if (!work.ways[i].only) {
        return 0;
      }
      grows = work.ways[i].way;
    } else {
      grows = cross(IVec3(e.st.frame.z), x - IVec3(e.st.frame.origin));
    }
    const IVec3 to_left =
        cross(Interval(f.sense) * n, Interval(f.trim[i].along ? 1.0 : -1.0) * grows);
    if (at != nullptr && left != nullptr) {
      *at = x;
      *left = to_left;
    }
    const Interval s = dot(IVec3(c) - x, to_left);
    const int now = s.lo() > 0.0 ? 1 : (s.hi() < 0.0 ? -1 : 0);
    if (now == 0 || (side != 0 && side != now)) {
      return 0;
    }
    side = now;
  }
  return side;
}
```
<!-- context:end -->

## Connections
- [[dot-hi()]] - `calls` [INFERRED]
- [[dot-lo()]] - `calls` [INFERRED]
- [[Data_1]] - `references` [EXTRACTED]
- [[NearEdges]] - `references` [EXTRACTED]
- [[PFace]] - `references` [EXTRACTED]
- [[Vec3]] - `references` [EXTRACTED]
- [[cross()_3]] - `calls` [INFERRED]
- [[dot()_5]] - `calls` [INFERRED]
- [[face_set_build.cpp]] - `contains` [EXTRACTED]
- [[nearest_on()_1]] - `calls` [INFERRED]
- [[normal_at()]] - `calls` [INFERRED]
- [[prepare_sphere()]] - `calls` [EXTRACTED]
- [[prepare_torus_rings()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_151
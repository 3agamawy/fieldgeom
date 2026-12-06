---
source_file: "src/brep/face_set_build.cpp"
type: "code"
community: "Community 58"
location: "L205"
tags:
  - graphify/code
  - graphify/INFERRED
  - community/Community_58
---

# prepare_sphere()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[face_set_build.cpp]] · [src/brep/face_set_build.cpp:205](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/face_set_build.cpp:205)

```cpp
// Sphere: finds directions from the centre whose side of the face is certain. For a point of
// the sphere, the piece of the sphere nearer to it than the nearest boundary point is free of
// boundary and touches the boundary there, so the point is on the same side of that edge as its
// neighbourhood: inside when that is the edge's left. (My own argument.)
bool prepare_sphere(const FaceSet::Data& d, PFace& f) {
  for (const TrimUse& use : f.trim) {
    if (d.edges[use.edge].st.kind != CurveKind::Circle) {
      return false;
    }
  }
  const Frame3& frame = f.g.frame;
  std::vector<Nearest> near(f.trim.size());
  for (int code = 0; code < 27; ++code) {
    const Vec3 way{static_cast<double>(code % 3 - 1), static_cast<double>(code / 3 % 3 - 1),
                   static_cast<double>(code / 9 - 1)};
    const double len = norm(way);
    if (!(len > 0.0)) {
      continue;
    }
    const Vec3 c = to_world(frame, (f.g.r / len) * way);
    double lo = kInf;
    double hi = kInf;
    for (std::size_t i = 0; i < f.trim.size(); ++i) {
      near[i] = nearest_on(d.edges[f.trim[i].edge].st, c);
      lo = std::min(lo, near[i].distance.lo());
      hi = std::min(hi, near[i].distance.hi());
    }
    if (!(lo >= 1e-3 * f.g.r)) {
      continue;
    }
    int side = 0;
    bool ok = true;
    for (std::size_t i = 0; i < f.trim.size() && ok; ++i) {
      if (near[i].distance.lo() > hi) {
        continue;
      }
      const Stretch& st = d.edges[f.trim[i].edge].st;
      const IVec3& x = near[i].point;
      IVec3 n;
      if (near[i].where != kInside || !normal_at(f.g, x, n)) {
        ok = false;
        break;
      }
      const IVec3 grows = cross(IVec3(st.frame.z), x - IVec3(st.frame.origin));
      const IVec3 left =
          cross(Interval(f.sense) * n, Interval(f.trim[i].along ? 1.0 : -1.0) * grows);
      const Interval s = dot(IVec3(c) - x, left);
      const int now = s.lo() > 0.0 ? 1 : (s.hi() < 0.0 ? -1 : 0);
      ok = now != 0 && (side == 0 || side == now);
      side = now;
    }
    if (ok && side != 0) {
      f.known.push_back({c, side > 0});
    }
  }
  return !f.known.empty();
}
```
<!-- context:end -->

## Connections
- [[dot-hi()]] - `calls` [INFERRED]
- [[dot-lo()]] - `calls` [INFERRED]
- [[dot-run()_2]] - `calls` [EXTRACTED]
- [[Data]] - `references` [EXTRACTED]
- [[PFace]] - `references` [EXTRACTED]
- [[cross()_1]] - `calls` [INFERRED]
- [[dot()_1]] - `calls` [INFERRED]
- [[face_set_build.cpp]] - `contains` [EXTRACTED]
- [[nearest_on()]] - `calls` [INFERRED]
- [[norm()]] - `calls` [INFERRED]
- [[normal_at()]] - `calls` [INFERRED]

#graphify/code #graphify/INFERRED #community/Community_58
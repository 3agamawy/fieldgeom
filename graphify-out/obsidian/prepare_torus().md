---
source_file: "src/brep/face_set_build.cpp"
type: "code"
community: "Community 151"
location: "L655"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_151
---

# prepare_torus()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[face_set_build.cpp]] · [src/brep/face_set_build.cpp:655](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/face_set_build.cpp:655)

```cpp
// Torus: reads the face as a rectangle in the two angles. Its edges must then be circles about
// the axis, which bound the turn about the tube, and circles about the tube's centre line, which
// bound the turn about the axis. Which side of an edge the face is on follows from the rule that
// a loop keeps its face on the left.
bool prepare_torus(const FaceSet::Data& d, PFace& f) {
  const Frame3& frame = f.g.frame;
  const double big = f.g.big;
  const double small = f.g.r;
  const double slop = std::max(4.0 * d.info.tolerance, 1e-9 * (big + small));
  int starts[2] = {0, 0};  // [0]: the turn about the axis. [1]: the turn about the tube
  int ends[2] = {0, 0};
  int whole[2] = {0, 0};  // edges that are whole circles, by what they bound
  int parts[2] = {0, 0};
  Dir2 from[2];
  Dir2 to[2];
  for (const TrimUse& use : f.trim) {
    const Stretch& st = d.edges[use.edge].st;
    if (st.kind != CurveKind::Circle) {
      return false;
    }
    const Vec3 c = to_local(frame, st.frame.origin);
    const double tilt = dot(st.frame.z, frame.z);
    const double off = hypot2(c.x, c.y);
    const double go = use.along ? 1.0 : -1.0;
    int which = 0;
    bool start = false;
    Dir2 at;
    if (std::fabs(std::fabs(tilt) - 1.0) <= 1e-9 && off <= slop) {
      which = 1;
      at = {st.a - big, c.z};
      if (std::fabs(hypot2(at.c, at.s) - small) > slop) {
        return false;
      }
      // Seen from outside, with the turn about the axis to the right, the tube's angle grows
      // upwards: a face on that side of the edge starts here.
      start = f.sense * (tilt > 0.0 ? 1.0 : -1.0) * go > 0.0;
    } else if (std::fabs(tilt) <= 1e-9 && std::fabs(off - big) <= slop && std::fabs(c.z) <= slop &&
               std::fabs(st.a - small) <= slop) {
      which = 0;
      at = {c.x, c.y};
      const Vec3 about = rotate(frame, Vec3{-c.y / off, c.x / off, 0.0});
      // Turning the way the circle's own axis says moves down the outside of the tube when
      // that axis points along the turn about the torus's axis.
      const double up = (dot(st.frame.z, about) > 0.0 ? -1.0 : 1.0) * go;
      start = f.sense * up < 0.0;
    } else {
      return false;
    }
    (start ? from : to)[which] = at;
    ++(start ? starts : ends)[which];
    ++(st.sweep == Sweep::Full ? whole : parts)[which];
  }
  Stretch* arcs[2] = {&f.around, &f.tube};
  for (int k = 0; k < 2; ++k) {
    arcs[k]->sweep = Sweep::Full;
    if (starts[k] == 0 && ends[k] == 0) {
      continue;
    }
    if (starts[k] != 1 || ends[k] != 1 || !arc_between(from[k], to[k], *arcs[k])) {
      return false;
    }
  }
  // Cut in one angle only: bounded by whole circles. Cut in both: by four arcs.
  const bool cut_around = f.around.sweep != Sweep::Full;
  const bool cut_tube = f.tube.sweep != Sweep::Full;
  if (cut_around && cut_tube) {
    return whole[0] == 0 && whole[1] == 0;
  }
  return parts[0] == 0 && parts[1] == 0;
}
```
<!-- context:end -->

## Connections
- [[dot-run()_4]] - `calls` [EXTRACTED]
- [[Data_1]] - `references` [EXTRACTED]
- [[PFace]] - `references` [EXTRACTED]
- [[arc_between()]] - `calls` [EXTRACTED]
- [[dot()_5]] - `calls` [INFERRED]
- [[face_set_build.cpp]] - `contains` [EXTRACTED]
- [[hypot2()]] - `calls` [INFERRED]
- [[rotate()]] - `calls` [INFERRED]
- [[to_local]] - `calls` [INFERRED]

#graphify/code #graphify/EXTRACTED #community/Community_151
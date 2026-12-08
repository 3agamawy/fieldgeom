---
source_file: "src/brep/patch.cpp"
type: "code"
community: "Community 190"
location: "L293"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_190
---

# from_extrusion()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[patch.cpp]] · [src/brep/patch.cpp:293](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/patch.cpp:293)

```cpp
const char* from_extrusion(const Model& m, const Surface& s, const Face& face, PatchSurface& out) {
  const std::vector<Vec3> corners = boundary_corners(m, face);
  if (corners.empty()) {
    return "has no end, and nothing bounds the face";
  }
  const Curve& c = m.curves[s.curve];
  const Vec3 way = s.frame.z;
  Range along;  // the part of a line that is swept
  if (c.kind == CurveKind::Line) {
    const Vec3 side = c.frame.x - dot(c.frame.x, way) * way;
    const double len2 = dot(side, side);
    if (!(len2 > 1e-12)) {
      return "sweeps a line along itself";
    }
    for (const Vec3& p : corners) {
      along.add(dot(p - c.frame.origin, side) / len2);
    }
  }
  Profile profile;
  if (const char* why = profile_of(m, c, along.lo, along.hi, profile)) {
    return why;
  }
  Range height;
  for (const Vec3& p : corners) {
    for (const Control& q : profile.points) {
      height.add(dot(p - Vec3{q.x / q.w, q.y / q.w, q.z / q.w}, way));
    }
  }
  out.du = profile.degree;
  out.dv = 1;
  out.rational = std::any_of(profile.points.begin(), profile.points.end(),
                             [](const Control& q) { return q.w != 1.0; });
  out.ku = profile.cuts;
  out.kv = {height.lo, height.hi};
  out.open = c.kind == CurveKind::Line ? 15 : 12;
  for (const Control& q : profile.points) {
    out.points.push_back(moved(q, height.lo * way));
    out.points.push_back(moved(q, height.hi * way));
  }
  return nullptr;
}
```
<!-- context:end -->

## Connections
- [[Face_16]] - `references` [EXTRACTED]
- [[Model_9]] - `references` [EXTRACTED]
- [[PatchSurface]] - `references` [EXTRACTED]
- [[Surface_10]] - `references` [EXTRACTED]
- [[boundary_corners()]] - `calls` [EXTRACTED]
- [[dot()_2]] - `calls` [INFERRED]
- [[moved()]] - `calls` [EXTRACTED]
- [[patch.cpp]] - `contains` [EXTRACTED]
- [[patches_of()]] - `calls` [EXTRACTED]
- [[profile_of()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_190
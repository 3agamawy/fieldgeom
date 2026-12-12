---
source_file: "src/brep/patch.cpp"
type: "code"
community: "Community 116"
location: "L470"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_116
---

# from_revolution()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[patch.cpp]] · [src/brep/patch.cpp:470](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/patch.cpp:470)

```cpp
const char* from_revolution(const Model& m, const Surface& s, const Face& face, PatchSurface& out) {
  const Curve& c = m.curves[s.curve];
  const Vec3 o = s.frame.origin;
  const Vec3 z = s.frame.z;
  Range along;
  if (c.kind == CurveKind::Line) {
    const std::vector<Vec3> corners = boundary_corners(m, face);
    if (corners.empty()) {
      return "has no end, and nothing bounds the face";
    }
    const Vec3 from = c.frame.origin - o;
    const double up = dot(c.frame.x, z);
    if (std::fabs(up) > 0.1) {
      for (const Vec3& p : corners) {
        along.add(dot(p - o - from, z) / up);
      }
    } else {
      double far = 0.0;
      for (const Vec3& p : corners) {
        far = std::max(far, norm(cross(p - o, z)));
      }
      const double most = 1.01 * (far + norm(cross(from, z)));
      along.add(-most);
      along.add(most);
    }
    // Where the line comes nearest to the axis. The tip of a cone belongs to the face when
    // nothing bounds the face on that side.
    const Vec3 out_by = c.frame.x - up * z;
    const double tip = -dot(from, out_by) / dot(out_by, out_by);
    if (dot(out_by, out_by) > 1e-12 && std::fabs(tip - along.lo) < 1e3 * (along.hi - along.lo)) {
      along.add(tip);
    }
  }
  Profile profile;
  if (const char* why = profile_of(m, c, along.lo, along.hi, profile)) {
    return why;
  }
  if (const char* why = keep_one_stretch(m, face, o, z, profile)) {
    return why;
  }
  if (c.kind == CurveKind::Line) {
    const double size = std::fabs(along.lo) + std::fabs(along.hi) + norm(c.frame.origin - o);
    const auto open = [&](const Control& q) {
      return norm(cross(patch::place(q) - o, z)) > 1e-6 * (1.0 + size);
    };
    out.open = static_cast<std::uint8_t>((open(profile.points.front()) ? 4 : 0) |
                                         (open(profile.points.back()) ? 8 : 0));
  }
  out.du = 2;
  out.dv = profile.degree;
  out.rational = true;
  out.ku = {0.0, 1.0, 2.0, 3.0, 4.0};
  out.kv = profile.cuts;
  const std::size_t n = static_cast<std::size_t>(profile.degree) + 1;
  for (int quarter = 0; quarter < 4; ++quarter) {
    for (std::size_t piece = 0; piece * n < profile.points.size(); ++piece) {
      for (int a = 0; a < 3; ++a) {
        for (std::size_t b = 0; b < n; ++b) {
          const Control& q = profile.points[piece * n + b];
          // From the axis to the control point, all of it times the weight.
          const Vec3 d = Vec3{q.x, q.y, q.z} - q.w * o;
          const Vec3 axis = q.w * o + dot(d, z) * z;
          const Vec3 out0 = d - dot(d, z) * z;
          const Vec3 out1 = cross(z, out0);
          const Vec3 turned[5] = {out0, out1, -out0, -out1, out0};
          if (a == 1) {
            const Vec3 p = kHalfRoot * (axis + turned[quarter] + turned[quarter + 1]);
            out.points.push_back({p.x, p.y, p.z, kHalfRoot * q.w});
          } else {
            const Vec3 p = axis + turned[a == 0 ? quarter : quarter + 1];
            out.points.push_back({p.x, p.y, p.z, q.w});
          }
        }
      }
    }
  }
  return nullptr;
}
```
<!-- context:end -->

## Connections
- [[Face_3]] - `references` [EXTRACTED]
- [[Model_3]] - `references` [EXTRACTED]
- [[PatchSurface]] - `references` [EXTRACTED]
- [[Surface_3]] - `references` [EXTRACTED]
- [[boundary_corners()]] - `calls` [EXTRACTED]
- [[cross()_3]] - `calls` [INFERRED]
- [[dot()_5]] - `calls` [INFERRED]
- [[keep_one_stretch()]] - `calls` [EXTRACTED]
- [[norm()_3]] - `calls` [INFERRED]
- [[patch.cpp]] - `contains` [EXTRACTED]
- [[patches_of()]] - `calls` [EXTRACTED]
- [[profile_of()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_116
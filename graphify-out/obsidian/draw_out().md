---
source_file: "tests/shell_test.cpp"
type: "code"
community: "Community 206"
location: "L108"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_206
---

# draw_out()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[shell_test.cpp]] · [tests/shell_test.cpp:108](vscode://file/C:/Users/3agamawy/fieldgeom/tests/shell_test.cpp:108)

```cpp
// Adds the faces of a profile drawn out from z0 to z1 to the first shell of `m`. A corner that
// several sides share gives one upright edge, so a profile that touches itself at a corner gives a
// solid that touches itself along an edge. Returns the number of the first upright edge.
std::uint32_t draw_out(Model& m, const Profile& profile, double z0, double z1) {
  m.solids.resize(1);
  m.solids[0].shells.resize(1);
  const auto v = static_cast<std::uint32_t>(m.vertices.size());
  const auto n = static_cast<std::uint32_t>(profile.corners.size());
  const auto upright = static_cast<std::uint32_t>(m.edges.size());
  const auto rim = upright + n;  // the lower edge of side i is rim + 2 i, the upper one follows
  const auto edge = [&](fg::brep::CurveKind kind, const fg::Frame3& frame, double radius,
                        std::uint32_t v0, std::uint32_t v1, double t1) {
    fg::brep::Curve c;
    c.kind = kind;
    c.frame = frame;
    c.params = {radius, 0.0};
    fg::brep::Edge e;
    e.curve = static_cast<std::uint32_t>(m.curves.size());
    e.v0 = v0;
    e.v1 = v1;
    e.t1 = t1;
    m.curves.push_back(c);
    m.edges.push_back(e);
  };
  const auto face = [&](SurfaceKind kind, const fg::Frame3& frame, double radius, bool same,
                        std::vector<Loop> loops) {
    fg::brep::Surface s;
    s.kind = kind;
    s.frame = frame;
    s.params = {radius, 0.0, 0.0, 0.0};
    Face f;
    f.surface = static_cast<std::uint32_t>(m.surfaces.size());
    f.same_sense = same;
    f.loops = std::move(loops);
    m.solids[0].shells[0].faces.push_back(static_cast<std::uint32_t>(m.faces.size()));
    m.surfaces.push_back(s);
    m.faces.push_back(std::move(f));
  };
  const Vec3 Z{0.0, 0.0, 1.0};
  for (const double z : {z0, z1}) {
    for (const Vec3& c : profile.corners) {
      fg::brep::Vertex vertex;
      vertex.point = c + z * Z;
      m.vertices.push_back(vertex);
    }
  }
  for (std::uint32_t i = 0; i < n; ++i) {
    edge(fg::brep::CurveKind::Line, {m.vertices[v + i].point, Z, {1, 0, 0}, {0, 1, 0}}, 0.0, v + i,
         v + i + n, z1 - z0);
  }
  for (const Side& s : profile.sides) {
    for (const std::uint32_t up : {0U, n}) {
      const Vec3 a = m.vertices[v + s.from + up].point;
      const Vec3 b = m.vertices[v + s.to + up].point;
      if (s.radius == 0.0) {
        const Vec3 x = along(b - a);
        edge(fg::brep::CurveKind::Line, {a, x, cross(Z, x), Z}, 0.0, v + s.from + up, v + s.to + up,
             norm(b - a));
      } else {
        fg::Frame3 f = arc_frame(profile, s);
        f.origin.z = a.z;
        edge(fg::brep::CurveKind::Circle, f, s.radius, v + s.from + up, v + s.to + up,
             sweep_of(profile, s));
      }
    }
  }
  for (std::uint32_t i = 0; i < profile.sides.size(); ++i) {
    const Side& s = profile.sides[i];
    Loop loop;
    loop.coedges = {{rim + 2 * i, false},
                    {upright + s.to, false},
                    {rim + 2 * i + 1, true},
                    {upright + s.from, true}};
    if (s.radius == 0.0) {
      const Vec3 x = along(profile.corners[s.to] - profile.corners[s.from]);
      face(SurfaceKind::Plane, {profile.corners[s.from], x, Z, cross(x, Z)}, 0.0, true, {loop});
    } else {
      face(SurfaceKind::Cylinder, {s.centre, {1, 0, 0}, {0, 1, 0}, Z}, s.radius, s.left, {loop});
    }
  }
```
*… 18 more lines: [tests/shell_test.cpp:105-202](vscode://file/C:/Users/3agamawy/fieldgeom/tests/shell_test.cpp:105)*
<!-- context:end -->

## Connections
- [[Model_15]] - `references` [EXTRACTED]
- [[Profile_1]] - `references` [EXTRACTED]
- [[TEST()_13]] - `calls` [EXTRACTED]
- [[along()_1]] - `calls` [EXTRACTED]
- [[arc_frame()]] - `calls` [EXTRACTED]
- [[shell_test.cpp]] - `contains` [EXTRACTED]
- [[sweep_of()]] - `calls` [EXTRACTED]
- [[uint32_t_35]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_206
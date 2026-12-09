---
source_file: "tests/face_set_test.cpp"
type: "code"
community: "Community 242"
location: "L1394"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_242
---

# .model()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[face_set_test.cpp]] · [tests/face_set_test.cpp:1394](vscode://file/C:/Users/3agamawy/fieldgeom/tests/face_set_test.cpp:1394)

```cpp
  fg::brep::Model model() const {
    using namespace fg::brep;
    Model m;
    const auto index = [](const auto& v) { return static_cast<std::uint32_t>(v.size() - 1); };
    const auto vertex = [&](Vec3 p) {
      m.vertices.push_back({p, {}});
      return index(m.vertices);
    };
    const auto circle = [&](const fg::Frame3& f, double r) {
      Curve c;
      c.kind = CurveKind::Circle;
      c.frame = f;
      c.params[0] = r;
      m.curves.push_back(c);
      return index(m.curves);
    };
    const auto edge = [&](std::uint32_t curve, std::uint32_t a, std::uint32_t b, double t1) {
      Edge e;
      e.curve = curve;
      e.v0 = a;
      e.v1 = b;
      e.t1 = t1;
      m.edges.push_back(e);
      return index(m.edges);
    };
    const auto line = [&](std::uint32_t a, std::uint32_t b) {
      const Vec3 from = m.vertices[a].point;
      const Vec3 way = m.vertices[b].point - from;
      const double len = fg::norm(way);
      Curve c;
      c.kind = CurveKind::Line;
      c.frame.origin = from;
      c.frame.x = way / len;
      c.frame.y = fg::any_perpendicular(c.frame.x);
      c.frame.y = c.frame.y / fg::norm(c.frame.y);
      c.frame.z = fg::cross(c.frame.x, c.frame.y);
      m.curves.push_back(c);
      return edge(index(m.curves), a, b, len);
    };
    const auto face = [&](SurfaceKind kind, const fg::Frame3& f, std::vector<Loop> loops) {
      Surface s;
      s.kind = kind;
      s.frame = f;
      if (kind == SurfaceKind::Cone) {
        s.params = {pointed() ? -height * std::tan(angle) : r0(), angle, 0.0, 0.0};
      }
      m.surfaces.push_back(s);
      Face out;
      out.surface = index(m.surfaces);
      out.same_sense = true;
      out.loops = std::move(loops);
      m.faces.push_back(out);
    };
    constexpr double kTurn = 2.0 * 3.141592653589793;
    const fg::Frame3 f0 = frame(base);
    fg::Frame3 down = f0;  // the base faces away from the top
    down.z = -1.0 * axis;
    down.y = fg::cross(down.z, down.x);
    if (pointed()) {
      // The apex is at `base`, the round base `-height` above it, and nothing marks the apex.
      const fg::Frame3 f1 = frame(base - height * axis);
      const double r = -height * std::tan(angle);
      const std::uint32_t c = circle(f1, r);
      const std::uint32_t v = vertex(fg::to_world(f1, {r, 0.0, 0.0}));
      const std::uint32_t e = edge(c, v, v, kTurn);
      face(SurfaceKind::Cone, f1, {Loop{{{e, true}}, kNoIndex}});
      face(SurfaceKind::Plane, f1, {Loop{{{e, false}}, kNoIndex}});
    } else {
      const fg::Frame3 f1 = frame(base + height * axis);
      const std::uint32_t cb = circle(f0, r0());
      const std::uint32_t ct = circle(f1, r1());
      if (!halves) {
        const std::uint32_t b = vertex(fg::to_world(f0, {r0(), 0.0, 0.0}));
        const std::uint32_t t = vertex(fg::to_world(f1, {r1(), 0.0, 0.0}));
        const std::uint32_t eb = edge(cb, b, b, kTurn);
        const std::uint32_t et = edge(ct, t, t, kTurn);
        face(SurfaceKind::Cone, f0, {Loop{{{eb, false}}, kNoIndex}, Loop{{{et, true}}, kNoIndex}});
        face(SurfaceKind::Plane, down, {Loop{{{eb, true}}, kNoIndex}});
        face(SurfaceKind::Plane, f1, {Loop{{{et, false}}, kNoIndex}});
      } else {
```
*… 28 more lines: [tests/face_set_test.cpp:1394-1501](vscode://file/C:/Users/3agamawy/fieldgeom/tests/face_set_test.cpp:1394)*
<!-- context:end -->

## Connections
- [[dot-frame()_2]] - `calls` [EXTRACTED]
- [[dot-pointed()]] - `calls` [EXTRACTED]
- [[dot-r0()]] - `calls` [EXTRACTED]
- [[dot-r1()]] - `calls` [EXTRACTED]
- [[Frustum]] - `method` [EXTRACTED]
- [[Model_10]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_242
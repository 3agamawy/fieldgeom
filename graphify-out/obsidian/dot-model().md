---
source_file: "tests/face_set_test.cpp"
type: "code"
community: "Community 175"
location: "L1088"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_175
---

# .model()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[face_set_test.cpp]] · [tests/face_set_test.cpp:1088](vscode://file/C:/Users/3agamawy/fieldgeom/tests/face_set_test.cpp:1088)

```cpp
  fg::brep::Model model() const {
    using namespace fg::brep;
    Model m;
    const auto frame = [](Vec3 o, Vec3 x, Vec3 z) {
      fg::Frame3 f;
      f.origin = o;
      f.x = x;
      f.y = fg::cross(z, x);
      f.z = z;
      return f;
    };
    const auto index = [](const auto& v) { return static_cast<std::uint32_t>(v.size() - 1); };
    const auto line = [&](std::uint32_t a, std::uint32_t b) {
      const Vec3 from = m.vertices[a].point;
      const Vec3 way = m.vertices[b].point - from;
      const double len = fg::norm(way);
      const Vec3 x = way / len;
      const Vec3 up = std::fabs(x.z) > 0.5 ? Vec3{1.0, 0.0, 0.0} : Vec3{0.0, 0.0, 1.0};
      Curve c;
      c.kind = CurveKind::Line;
      c.frame = frame(from, x, up);
      m.curves.push_back(c);
      Edge e;
      e.curve = index(m.curves);
      e.v0 = a;
      e.v1 = b;
      e.t1 = len;
      m.edges.push_back(e);
      return index(m.edges);
    };
    const auto face = [&](SurfaceKind kind, const fg::Frame3& f, double r, bool same_sense,
                          std::vector<Loop> loops) {
      Surface s;
      s.kind = kind;
      s.frame = f;
      s.params[0] = r;
      m.surfaces.push_back(s);
      Face out;
      out.surface = index(m.surfaces);
      out.same_sense = same_sense;
      out.loops = std::move(loops);
      m.faces.push_back(out);
    };
    const auto n = static_cast<std::uint32_t>(kSides);
    for (const double z : {-kHalf, kHalf}) {
      for (const Vec3& c : corner) {
        m.vertices.push_back({{c.x, c.y, z}, {}});
      }
    }
    for (const std::uint32_t level : {0U, n}) {
      for (std::uint32_t i = 0; i < n; ++i) {
        line(level + i, level + (i + 1) % n);  // edge number level + i
      }
    }
    for (std::uint32_t i = 0; i < n; ++i) {
      line(i, n + i);  // edge number 2 n + i
    }
    Loop bottom;
    Loop top;
    for (std::uint32_t i = 0; i < n; ++i) {
      bottom.coedges.push_back({n - 1 - i, true});
      top.coedges.push_back({n + i, false});
      Loop side;
      side.coedges = {{i, false}, {2 * n + (i + 1) % n, false}, {n + i, true}, {2 * n + i, true}};
      const Vec3 way = m.vertices[(i + 1) % n].point - m.vertices[i].point;
      const Vec3 x = way / fg::norm(way);
      face(SurfaceKind::Plane, frame(m.vertices[i].point, x, {x.y, -x.x, 0.0}), 0.0, true, {side});
    }
    std::vector<Loop> low{bottom};
    std::vector<Loop> high{top};
    for (const Vec3& h : hole) {
      const double r = h.z;
      std::uint32_t ring[2];
      for (const int level : {0, 1}) {
        const double z = level == 0 ? -kHalf : kHalf;
        m.vertices.push_back({{h.x + r, h.y, z}, {}});
        Curve c;
        c.kind = CurveKind::Circle;
        c.frame = frame({h.x, h.y, z}, {1.0, 0.0, 0.0}, {0.0, 0.0, 1.0});
        c.params[0] = r;
```
*… 27 more lines: [tests/face_set_test.cpp:1088-1194](vscode://file/C:/Users/3agamawy/fieldgeom/tests/face_set_test.cpp:1088)*
<!-- context:end -->

## Connections
- [[Model_11]] - `references` [EXTRACTED]
- [[Star]] - `method` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_175
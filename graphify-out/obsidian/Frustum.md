---
source_file: "tests/face_set_test.cpp"
type: "code"
community: "Community 242"
location: "L1372"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_242
---

# Frustum

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[face_set_test.cpp]] · [tests/face_set_test.cpp:1372](vscode://file/C:/Users/3agamawy/fieldgeom/tests/face_set_test.cpp:1372)

```cpp
// ------------------------------------------------------------- a box no larger than the solid
// A frustum of a cone whose apex lies far away, as the drafted wall of a moulded part. It is
// written whole (two round loops) or in two halves, each bounded by two arcs and two straight
// lines, as many CAD systems write it. `apex` 0: the cone runs up to its apex, with no edge there.
struct Frustum {
  Vec3 base;      // the centre of the base
  Vec3 axis;      // unit, from the base to the top
  double angle;   // half angle, radians
  double apex;    // from the apex to the base, mm
  double height;  // from the base to the top, mm. Negative: the cone ends at its apex
  bool halves;
  const char* name;

  double r0() const { return apex * std::tan(angle); }
  double r1() const { return (apex + height) * std::tan(angle); }
  bool pointed() const { return height < 0.0; }
  fg::Frame3 frame(Vec3 o) const {
    fg::Frame3 f;
    f.origin = o;
    f.z = axis;
    f.x = fg::any_perpendicular(axis);
    f.x = f.x / fg::norm(f.x);
    f.y = fg::cross(f.z, f.x);
    return f;
  }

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
```
*… 97 more lines: [tests/face_set_test.cpp:1368-1544](vscode://file/C:/Users/3agamawy/fieldgeom/tests/face_set_test.cpp:1368)*
<!-- context:end -->

## Connections
- [[dot-box()_2]] - `method` [EXTRACTED]
- [[dot-distance()_1]] - `method` [EXTRACTED]
- [[dot-frame()_2]] - `method` [EXTRACTED]
- [[dot-model()_1]] - `method` [EXTRACTED]
- [[dot-pointed()]] - `method` [EXTRACTED]
- [[dot-r0()]] - `method` [EXTRACTED]
- [[dot-r1()]] - `method` [EXTRACTED]
- [[Vec3]] - `references` [EXTRACTED]
- [[angle_1]] - `defines` [EXTRACTED]
- [[apex_1]] - `defines` [EXTRACTED]
- [[axis_2]] - `defines` [EXTRACTED]
- [[base]] - `defines` [EXTRACTED]
- [[face_set_test.cpp]] - `contains` [EXTRACTED]
- [[halves_1]] - `defines` [EXTRACTED]
- [[height_1]] - `defines` [EXTRACTED]
- [[name_24]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_242
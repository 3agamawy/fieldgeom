---
source_file: "tests/face_set_test.cpp"
type: "code"
community: "Community 175"
location: "L1069"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_175
---

# Star

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[face_set_test.cpp]] · [tests/face_set_test.cpp:1069](vscode://file/C:/Users/3agamawy/fieldgeom/tests/face_set_test.cpp:1069)

```cpp
// ------------------------------------------------------------- faces with many edges
// A prism over a star with 400 sides and seven round holes: its top and bottom have 407 edges each,
// so they are searched through the hierarchy over a face's edges. The reference is the distance
// to a polygon with round holes, pulled straight up, which has a closed form.
struct Star {
  static constexpr int kSides = 400;
  static constexpr double kHalf = 4.0;  // half the height
  std::vector<Vec3> corner;             // z = 0
  std::vector<Vec3> hole;               // the centre, with the radius in z

  Star() {
    for (int i = 0; i < kSides; ++i) {
      const double a = 2.0 * 3.141592653589793 * i / kSides;
      const double r = (i % 2 == 0 ? 50.0 : 47.0) + 4.0 * std::sin(5.0 * a);
      corner.push_back({r * std::cos(a) + 3.0, r * std::sin(a) - 2.0, 0.0});
    }
    hole.push_back({3.0, -2.0, 9.0});
    for (int i = 0; i < 6; ++i) {
      const double a = 2.0 * 3.141592653589793 * (i + 0.2) / 6;
      hole.push_back({3.0 + 27.0 * std::cos(a), -2.0 + 27.0 * std::sin(a), 4.0 + 0.5 * i});
    }
  }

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
```
*… 76 more lines: [tests/face_set_test.cpp:1065-1220](vscode://file/C:/Users/3agamawy/fieldgeom/tests/face_set_test.cpp:1065)*
<!-- context:end -->

## Connections
- [[dot-Star()]] - `method` [EXTRACTED]
- [[dot-distance()]] - `method` [EXTRACTED]
- [[dot-model()_1]] - `method` [EXTRACTED]
- [[Vec3]] - `references` [EXTRACTED]
- [[corner_2]] - `defines` [EXTRACTED]
- [[face_set_test.cpp]] - `contains` [EXTRACTED]
- [[hole]] - `defines` [EXTRACTED]
- [[kHalf]] - `defines` [EXTRACTED]
- [[kSides]] - `defines` [EXTRACTED]
- [[vector_38]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_175
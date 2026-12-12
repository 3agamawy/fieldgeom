---
source_file: "src/dfm/dfm.cpp"
type: "code"
community: "Community 211"
location: "L427"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_211
---

# corners()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[dfm.cpp]] · [src/dfm/dfm.cpp:427](vscode://file/C:/Users/3agamawy/fieldgeom/src/dfm/dfm.cpp:427)

```cpp
// ---------------------------------------------------------------------- corners and the tool
Corners corners(const Body& body, const mesh::Creases& creases,
                std::span<const view::Witness> points, double tool_radius, const Vec3& tool_way,
                double tilt) {
  Corners out;
  out.tool_radius = tool_radius;
  out.tool_way = unit(tool_way);
  if (body.program == nullptr || !(norm(out.tool_way) > 0.5)) return out;
  const Vec3& axis = out.tool_way;
  const double along_tool = std::cos(tilt * std::numbers::pi / 180.0);
  const double square_to_tool = std::sin(tilt * std::numbers::pi / 180.0);

  // Sharp ones: concave edges that run along the tool.
  std::map<std::pair<std::uint64_t, std::uint64_t>, Corner> sharp;
  for (const mesh::CreasePoint& c : creases.points) {
    if (c.kind != mesh::CreaseKind::Concave) continue;
    if (std::abs(dot(c.along, axis)) < along_tool) continue;
    Corner& k = sharp[{c.a.bits, c.b.bits}];
    if (k.points == 0) {
      k.sharp = true;
      k.radius = 0.0;
      k.a = c.a;
      k.b = c.b;
      k.at = c.point;
      k.fits = false;
    }
    ++k.points;
  }
  for (const auto& [pair, k] : sharp) out.corners.push_back(k);

  // Round ones: walls that stand along the tool and are hollow in the section square to it.
  // A few points of every face are enough to know its radius.
  std::map<std::uint64_t, std::vector<std::size_t>> of_face;
  for (std::size_t i = 0; i < points.size(); ++i) {
    if (std::abs(dot(unit(points[i].normal), axis)) > square_to_tool) continue;
    of_face[points[i].patch.bits].push_back(i);
  }
  constexpr std::size_t kSamples = 24;
  for (const auto& [bits, list] : of_face) {
    Corner k;
    const std::size_t stride = std::max<std::size_t>(1, list.size() / kSamples);
    for (std::size_t q = 0; q < list.size(); q += stride) {
      const view::Witness& w = points[list[q]];
      const query::Curvature c = query::curvature(*body.program, w.point);
      out.asked += c.evaluations;
      if (!c.found) continue;
      Vec3 level = cross(axis, c.normal);  // along the wall, square to the tool
      const double l = norm(level);
      if (!(l > 0.5)) continue;
      level = level / l;
      const double c1 = dot(level, c.d1);
      const double c2 = dot(level, c.d2);
      const double bend = c.k1 * c1 * c1 + c.k2 * c2 * c2;  // Euler: the curvature along `level`
      if (!(bend < -1e-9)) continue;                        // flat or bulging: no inside corner
      const double radius = -1.0 / bend;
      if (k.points == 0 || radius < k.radius) {
        k.radius = radius;
        k.at = c.point;
      }
      ++k.points;
    }
    if (k.points == 0) continue;
    k.sharp = false;
    k.a = PatchId::from_bits(bits);
    k.fits = k.radius >= tool_radius * (1.0 - 1e-9);
    out.corners.push_back(k);
  }
  std::sort(out.corners.begin(), out.corners.end(), [](const Corner& x, const Corner& y) {
    if (x.fits != y.fits) return !x.fits;
    if (x.radius != y.radius) return x.radius < y.radius;
    return x.a.bits != y.a.bits ? x.a.bits < y.a.bits : x.b.bits < y.b.bits;
  });
  for (const Corner& k : out.corners) out.refused += k.fits ? 0 : 1;
  return out;
}
```
<!-- context:end -->

## Connections
- [[dot-from_bits()]] - `calls` [EXTRACTED]
- [[Body_2]] - `references` [EXTRACTED]
- [[Creases]] - `references` [EXTRACTED]
- [[Vec3]] - `references` [EXTRACTED]
- [[Witness_3]] - `references` [EXTRACTED]
- [[cross()_4]] - `calls` [INFERRED]
- [[dfm.cpp]] - `contains` [EXTRACTED]
- [[dot()_5]] - `calls` [INFERRED]
- [[norm()_2]] - `calls` [INFERRED]
- [[span_16]] - `references` [EXTRACTED]
- [[unit()_4]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_211
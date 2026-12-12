---
source_file: "src/mesh/export.cpp"
type: "code"
community: "Community 246"
location: "L633"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_246
---

# creases()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[export.cpp]] · [src/mesh/export.cpp:633](vscode://file/C:/Users/3agamawy/fieldgeom/src/mesh/export.cpp:633)

```cpp
Creases creases(const compile::Program& program, const eval::Evaluator& evaluator,
                const ExportMesh& mesh) {
  (void)program;
  Creases out;
  out.points.reserve(mesh.edges.size());
  std::vector<Vec3> beside;
  std::vector<std::size_t> asked_for;
  const double step = 1e-3 * (mesh.cell > 0.0 ? mesh.cell : 1.0);
  for (const EdgePoint& e : mesh.edges) {
    CreasePoint c;
    c.point = mesh.points[e.point];
    c.a = e.a;
    c.b = e.b;
    const Vec3 turn = cross(e.normal_a, e.normal_b);
    const double sine = norm(turn);
    c.angle = std::atan2(sine, dot(e.normal_a, e.normal_b)) * 180.0 / std::numbers::pi;
    if (c.angle > kSmoothDegrees && sine > 0.0) {
      c.along = turn / sine;
      const Vec3 across = e.normal_a - e.normal_b;
      beside.push_back(c.point + (step / norm(across)) * across);
      asked_for.push_back(out.points.size());
      c.kind = CreaseKind::Convex;  // until the field says otherwise, below
    }
    out.points.push_back(c);
  }
  std::vector<eval::Sample> samples;
  ask(evaluator, beside, false, 0.0, samples, out.asked);
  for (std::size_t q = 0; q < beside.size(); ++q) {
    out.points[asked_for[q]].kind =
        samples[q].value < 0.0 ? CreaseKind::Concave : CreaseKind::Convex;
  }
  // By pair of faces.
  std::map<std::pair<std::uint64_t, std::uint64_t>, Crease> by_pair;
  for (const CreasePoint& c : out.points) {
    const auto [it, added] = by_pair.try_emplace({c.a.bits, c.b.bits});
    Crease& e = it->second;
    if (added) {
      e.a = c.a;
      e.b = c.b;
      e.kind = c.kind;
      e.least_angle = c.angle;
      e.most_angle = c.angle;
      e.at = c.point;
    }
    if (e.kind != c.kind) e.kind = CreaseKind::Mixed;
    e.least_angle = std::min(e.least_angle, c.angle);
    e.most_angle = std::max(e.most_angle, c.angle);
    ++e.points;
  }
  out.edges.reserve(by_pair.size());
  for (const auto& [pair, e] : by_pair) out.edges.push_back(e);
  return out;
}
```
<!-- context:end -->

## Connections
- [[Evaluator]] - `references` [EXTRACTED]
- [[ExportMesh]] - `references` [EXTRACTED]
- [[Program]] - `references` [EXTRACTED]
- [[What was built otherwise than written here]] - `references` [INFERRED]
- [[ask()_2]] - `calls` [EXTRACTED]
- [[cross()_3]] - `calls` [INFERRED]
- [[dot()_5]] - `calls` [INFERRED]
- [[export.cpp]] - `contains` [EXTRACTED]
- [[norm()_3]] - `calls` [INFERRED]

#graphify/code #graphify/EXTRACTED #community/Community_246
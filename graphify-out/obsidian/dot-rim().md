---
source_file: "src/feature/recognise.cpp"
type: "code"
community: "Community 238"
location: "L220"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_238
---

# .rim()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[recognise.cpp]] · [src/feature/recognise.cpp:220](vscode://file/C:/Users/3agamawy/fieldgeom/src/feature/recognise.cpp:220)

```cpp
  // Is the edge a circle about the wall's axis, on the wall? Then where, and how far round.
  bool rim(const Round& round, std::uint32_t e, double& w, double& span) const {
    if (e >= model_.edges.size()) return false;
    const brep::Edge& edge = model_.edges[e];
    if (edge.curve >= model_.curves.size()) return false;
    const brep::Curve& c = model_.curves[edge.curve];
    if (c.kind != brep::CurveKind::Circle) return false;
    if (norm(cross(c.frame.z, round.z)) > 1e-7) return false;
    if (round.off_axis(c.frame.origin) > tol_) return false;
    w = round.along(c.frame.origin);
    if (std::abs(c.params[0] - round.radius(w)) > tol_) return false;
    if (edge.v0 == edge.v1) {
      span = kTurn;
      return true;
    }
    if (edge.v0 >= model_.vertices.size() || edge.v1 >= model_.vertices.size()) return false;
    const auto angle = [&](std::uint32_t v) {
      const Vec3 d = model_.vertices[v].point - c.frame.origin;
      return std::atan2(dot(d, c.frame.y), dot(d, c.frame.x));
    };
    span = edge.same_sense ? angle(edge.v1) - angle(edge.v0) : angle(edge.v0) - angle(edge.v1);
    while (span <= 1e-12) span += kTurn;
    while (span > kTurn) span -= kTurn;
    return true;
  }
```
<!-- context:end -->

## Connections
- [[dot-borders()]] - `calls` [EXTRACTED]
- [[Reader_1]] - `method` [EXTRACTED]
- [[Round]] - `references` [EXTRACTED]
- [[cross()_4]] - `calls` [INFERRED]
- [[dot()_5]] - `calls` [INFERRED]
- [[norm()_2]] - `calls` [INFERRED]
- [[uint32_t_45]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_238
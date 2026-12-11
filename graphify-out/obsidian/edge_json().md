---
source_file: "apps/service/face.cpp"
type: "code"
community: "Community 290"
location: "L109"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_290
---

# edge_json()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[face.cpp]] · [apps/service/face.cpp:109](vscode://file/C:/Users/3agamawy/fieldgeom/apps/service/face.cpp:109)

```cpp
void edge_json(const brep::Model& m, const brep::Edge& e, const ToModel& to, JsonWriter& w) {
  w.begin_object(true);
  w.key("id").count(e.source.entity_id);
  const brep::Curve* c = curve_of(m, e);
  w.key("kind").text(c != nullptr ? brep::to_string(c->kind) : "unknown");
  const bool ends = e.v0 < m.vertices.size() && e.v1 < m.vertices.size();
  if (c != nullptr && c->kind == brep::CurveKind::Line && ends) {
    w.key("length").exact(to.length(norm(m.vertices[e.v1].point - m.vertices[e.v0].point)));
  } else if (c != nullptr && c->kind == brep::CurveKind::Circle && ends) {
    const double r = c->params[0];
    w.key("radius").exact(to.length(r));
    w.key("diameter").exact(to.length(2.0 * r));
    w.key("length").exact(to.length(r * sweep(m, e, *c)));
  } else {
    if (c != nullptr && c->kind == brep::CurveKind::Ellipse) {
      w.key("radii").begin_array(true);
      w.exact(to.length(c->params[0])).exact(to.length(c->params[1]));
      w.end_array();
    }
    // Along a polyline that keeps within kChord of the curve: a little short, never long.
    std::vector<Vec3> points;
    if (brep::edge_polyline(m, e, kChord, points)) {
      double length = 0.0;
      for (std::size_t i = 1; i < points.size(); ++i) length += norm(points[i] - points[i - 1]);
      w.key("length").exact(to.length(length));
      w.key("measured_within").number(kChord);
    }
  }
  w.end_object();
}
```
<!-- context:end -->

## Connections
- [[Edge_16]] - `references` [EXTRACTED]
- [[JsonWriter]] - `references` [EXTRACTED]
- [[Model_24]] - `references` [EXTRACTED]
- [[ToModel]] - `references` [EXTRACTED]
- [[curve_of()]] - `calls` [EXTRACTED]
- [[design_face_json()]] - `calls` [EXTRACTED]
- [[face.cpp]] - `contains` [EXTRACTED]
- [[face_json()]] - `calls` [EXTRACTED]
- [[sweep()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_290
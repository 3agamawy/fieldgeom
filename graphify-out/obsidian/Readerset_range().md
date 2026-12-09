---
source_file: "src/step/reader_topology.cpp"
type: "code"
community: "Community 284"
location: "L47"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_284
---

# Reader::set_range()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::step::Reader::set_range` · in [[reader_topology.cpp]] · [src/step/reader_topology.cpp:47](vscode://file/C:/Users/3agamawy/fieldgeom/src/step/reader_topology.cpp:47)

```cpp
// Where the edge runs on its curve, from the positions of its two vertices.
void Reader::set_range(brep::Edge& e, Inst inst) {
  const brep::Model& m = part_->model;
  const brep::Curve& c = m.curves[e.curve];
  const Vec3 p0 = m.vertices[e.v0].point;
  const Vec3 p1 = m.vertices[e.v1].point;
  if (c.kind == brep::CurveKind::BSpline && c.spline != brep::kNoIndex) {
    // The parameters nearest to the two vertices. On a closed curve the edge may pass the place
    // where the curve starts: its second parameter then lies beyond the curve's range.
    const brep::BSplineCurve& s = m.splines[c.spline];
    const double lo = s.knots[s.degree];
    const double hi = s.knots[s.points.size()];
    const double around = e.same_sense ? hi - lo : lo - hi;
    const bool closed = brep::is_closed(s);
    double size = 0.0;
    for (const Vec3& q : s.points) size = std::max(size, norm(q - s.points[0]));
    e.t0 = brep::parameter_of(s, p0);
    if (e.v0 == e.v1 || (closed && norm(p1 - p0) <= 1e-7 * size)) {
      if (e.v0 != e.v1) {
        diag(Severity::Warning, "step.coincident_vertices", inst,
             label(inst) + " has two different vertices at the same place on a closed curve",
             "it is read as running once around the whole curve");
      }
      if (closed) {
        e.t1 = e.t0 + around;
        return;
      }
      diag(Severity::Warning, "step.edge_curve_not_closed", inst,
           label(inst) + " starts and ends at one vertex, and its curve does not end where it " +
               "starts",
           "it is read as running along the whole curve");
      e.t0 = e.same_sense ? lo : hi;
      e.t1 = e.same_sense ? hi : lo;
      return;
    }
    double t1 = brep::parameter_of(s, p1);
    if (closed) {
      if (e.same_sense ? t1 <= e.t0 : t1 >= e.t0) t1 += around;
    } else if (t1 != e.t0 && (t1 > e.t0) != e.same_sense) {
      diag(Severity::Warning, "step.edge_direction", inst,
           label(inst) + " says it runs " + (e.same_sense ? "along" : "against") +
               " its curve, and its vertices lie the other way round",
           "the direction the vertices give is used");
      e.same_sense = t1 > e.t0;
    }
    e.t1 = t1;
    return;
  }
  if (!brep::is_conic(c.kind)) return;
  e.t0 = brep::parameter_of(c, p0);
  if (c.kind != brep::CurveKind::Circle && c.kind != brep::CurveKind::Ellipse) {
    // A line, a hyperbola or a parabola: an open curve, on which two points have one order.
    e.t1 = brep::parameter_of(c, p1);
    if (e.t1 != e.t0 && (e.t1 > e.t0) != e.same_sense) {
      diag(Severity::Warning, "step.edge_direction", inst,
           label(inst) + " says it runs " + (e.same_sense ? "along" : "against") + " its " +
               (c.kind == brep::CurveKind::Line ? "line" : "curve") +
               ", and its vertices lie the other way round",
           "the direction the vertices give is used");
      e.same_sense = e.t1 > e.t0;
    }
    return;
  }
  const double turn = e.same_sense ? kTwoPi : -kTwoPi;
  if (e.v0 == e.v1) {
    e.t1 = e.t0 + turn;
    return;
  }
  const double size = std::max(c.params[0], c.params[1]);
  if (norm(p1 - p0) <= 1e-7 * size) {
    diag(Severity::Warning, "step.coincident_vertices", inst,
         label(inst) + " has two different vertices at the same place on a closed curve",
         "it is read as running once around the whole curve");
    e.t1 = e.t0 + turn;
    return;
  }
  double t1 = brep::parameter_of(c, p1);
  if (e.same_sense) {
    if (t1 <= e.t0) t1 += kTwoPi;
  } else {
```
*… 4 more lines: [src/step/reader_topology.cpp:46-129](vscode://file/C:/Users/3agamawy/fieldgeom/src/step/reader_topology.cpp:46)*
<!-- context:end -->

## Connections
- [[dot-diag()]] - `calls` [EXTRACTED]
- [[dot-label()]] - `calls` [EXTRACTED]
- [[Edge_15]] - `references` [EXTRACTED]
- [[Inst_1]] - `references` [EXTRACTED]
- [[Reader]] - `method` [EXTRACTED]
- [[reader_topology.cpp]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_284
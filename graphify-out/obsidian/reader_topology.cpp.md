---
source_file: "src/step/reader_topology.cpp"
type: "code"
community: "Community 169"
location: "L1"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_169
---

# reader_topology.cpp

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

File [src/step/reader_topology.cpp](vscode://file/C:/Users/3agamawy/fieldgeom/src/step/reader_topology.cpp) · 437 lines

Recent commits:

- 2026-12-06 · `4be2b1e89` · step, brep: read hyperbolas and parabolas, read B-spline edge curves as known geometry
- 2026-12-03 · `2e072c142` · P1: B-spline edge curves read as data, edges as polylines, extents
- 2026-12-03 · `02b021fff` · P1: 10,000 corrupted copies through the whole reader, and the crash they found
- 2026-12-03 · `db82070d0` · P1 (in progress): STEP reader, B-rep checks and importer interface

Opening comment:

```cpp
// Vertices, edges, loops, faces, shells and solids.
```

> [!abstract]- Full source (437 lines)
> ```cpp
> // Vertices, edges, loops, faces, shells and solids.
> #include <algorithm>
> #include <cmath>
>
> #include "fieldgeom/brep/check.h"
> #include "fieldgeom/brep/tessellate.h"
> #include "reader_impl.h"
>
> namespace fg::step {
> namespace {
>
> constexpr double kTwoPi = 6.283185307179586476925286766559;
> constexpr std::string_view kNoVertex = "the edges that end at this vertex cannot be used";
> constexpr std::string_view kNoEdge = "the faces that use this edge lose it from their boundary";
> constexpr std::string_view kNoBound = "the face loses this part of its boundary";
> constexpr std::string_view kNoFace = "the shell is missing this face, so it is not closed";
> constexpr std::string_view kNoSolid = "the solid is not part of the result";
>
> }  // namespace
>
> std::uint32_t Reader::vertex(Inst v) {
>   if (std::uint32_t known = 0; built(v, 'v', known)) return known;
>   std::uint32_t result = kFailed;
>   if (!is(v, Ent::VERTEX_POINT)) {
>     diag(Severity::Error, "step.unexpected_type", v,
>          label(v) + " stands where a vertex with a point is needed", std::string(kNoVertex));
>     reported(v);
>   } else {
>     const Inst p = follow(v, a_.vertex_geometry, kNoVertex);
>     brep::Vertex out;
>     if (p == kNoInst) {
>       // reported by follow()
>     } else if (!point3(p, *ctx_, out.point)) {
>       unusable(v, a_.vertex_geometry, p, kNoVertex);
>     } else {
>       out.source = src(v);
>       part_->model.vertices.push_back(out);
>       result = static_cast<std::uint32_t>(part_->model.vertices.size() - 1);
>       use(v);
>     }
>   }
>   remember(v, 'v', result);
>   return result;
> }
>
> // Where the edge runs on its curve, from the positions of its two vertices.
> void Reader::set_range(brep::Edge& e, Inst inst) {
>   const brep::Model& m = part_->model;
>   const brep::Curve& c = m.curves[e.curve];
>   const Vec3 p0 = m.vertices[e.v0].point;
>   const Vec3 p1 = m.vertices[e.v1].point;
>   if (c.kind == brep::CurveKind::BSpline && c.spline != brep::kNoIndex) {
>     // The parameters nearest to the two vertices. On a closed curve the edge may pass the place
>     // where the curve starts: its second parameter then lies beyond the curve's range.
>     const brep::BSplineCurve& s = m.splines[c.spline];
>     const double lo = s.knots[s.degree];
>     const double hi = s.knots[s.points.size()];
>     const double around = e.same_sense ? hi - lo : lo - hi;
>     const bool closed = brep::is_closed(s);
>     double size = 0.0;
>     for (const Vec3& q : s.points) size = std::max(size, norm(q - s.points[0]));
>     e.t0 = brep::parameter_of(s, p0);
>     if (e.v0 == e.v1 || (closed && norm(p1 - p0) <= 1e-7 * size)) {
>       if (e.v0 != e.v1) {
>         diag(Severity::Warning, "step.coincident_vertices", inst,
>              label(inst) + " has two different vertices at the same place on a closed curve",
>              "it is read as running once around the whole curve");
>       }
>       if (closed) {
>         e.t1 = e.t0 + around;
>         return;
>       }
>       diag(Severity::Warning, "step.edge_curve_not_closed", inst,
>            label(inst) + " starts and ends at one vertex, and its curve does not end where it " +
>                "starts",
>            "it is read as running along the whole curve");
>       e.t0 = e.same_sense ? lo : hi;
>       e.t1 = e.same_sense ? hi : lo;
>       return;
>     }
>     double t1 = brep::parameter_of(s, p1);
>     if (closed) {
>       if (e.same_sense ? t1 <= e.t0 : t1 >= e.t0) t1 += around;
>     } else if (t1 != e.t0 && (t1 > e.t0) != e.same_sense) {
>       diag(Severity::Warning, "step.edge_direction", inst,
>            label(inst) + " says it runs " + (e.same_sense ? "along" : "against") +
>                " its curve, and its vertices lie the other way round",
>            "the direction the vertices give is used");
>       e.same_sense = t1 > e.t0;
>     }
>     e.t1 = t1;
>     return;
>   }
>   if (!brep::is_conic(c.kind)) return;
>   e.t0 = brep::parameter_of(c, p0);
>   if (c.kind != brep::CurveKind::Circle && c.kind != brep::CurveKind::Ellipse) {
>     // A line, a hyperbola or a parabola: an open curve, on which two points have one order.
>     e.t1 = brep::parameter_of(c, p1);
>     if (e.t1 != e.t0 && (e.t1 > e.t0) != e.same_sense) {
>       diag(Severity::Warning, "step.edge_direction", inst,
>            label(inst) + " says it runs " + (e.same_sense ? "along" : "against") + " its " +
>                (c.kind == brep::CurveKind::Line ? "line" : "curve") +
>                ", and its vertices lie the other way round",
>            "the direction the vertices give is used");
>       e.same_sense = e.t1 > e.t0;
>     }
>     return;
>   }
>   const double turn = e.same_sense ? kTwoPi : -kTwoPi;
>   if (e.v0 == e.v1) {
>     e.t1 = e.t0 + turn;
>     return;
>   }
>   const double size = std::max(c.params[0], c.params[1]);
>   if (norm(p1 - p0) <= 1e-7 * size) {
>     diag(Severity::Warning, "step.coincident_vertices", inst,
>          label(inst) + " has two different vertices at the same place on a closed curve",
>          "it is read as running once around the whole curve");
>     e.t1 = e.t0 + turn;
>     return;
>   }
>   double t1 = brep::parameter_of(c, p1);
>   if (e.same_sense) {
>     if (t1 <= e.t0) t1 += kTwoPi;
>   } else {
>     if (t1 >= e.t0) t1 -= kTwoPi;
>   }
>   e.t1 = t1;
> }
>
> std::uint32_t Reader::edge(Inst e) {
>   if (std::uint32_t known = 0; built(e, 'e', known)) return known;
>   std::uint32_t result = kFailed;
>   if (!is(e, Ent::EDGE_CURVE)) {
>     diag(Severity::Error, "step.unexpected_type", e,
>          label(e) + " stands where an edge with a curve is needed", std::string(kNoEdge));
>     reported(e);
>   } else {
>     const Inst start = follow(e, a_.edge_start, kNoEdge);
>     const Inst end = start == kNoInst ? kNoInst : follow(e, a_.edge_end, kNoEdge);
>     if (end != kNoInst) {
>       brep::Edge out;
>       out.v0 = vertex(start);
>       out.v1 = out.v0 == kFailed ? kFailed : vertex(end);
>       if (out.v0 == kFailed) {
>         unusable(e, a_.edge_start, start, kNoEdge);
>       } else if (out.v1 == kFailed) {
>         unusable(e, a_.edge_end, end, kNoEdge);
>       } else if (!flag(get(e, a_.edge_same_sense), out.same_sense)) {
>         diag(Severity::Error, "step.invalid_instance", e,
>              label(e) + " does not say whether it runs along its curve or against it",
>              std::string(kNoEdge));
>         reported(e);
>       } else {
>         out.source = src(e);
>         out.curve = curve(e);
>         set_range(out, e);
>         part_->model.edges.push_back(out);
>         result = static_cast<std::uint32_t>(part_->model.edges.size() - 1);
>         use(e);
>       }
>     }
>   }
>   remember(e, 'e', result);
>   return result;
> }
>
> // Reads one bound of a face into `face.loops`, in the direction that has the face on its left.
> // `lost` counts what could not be read. Returns false when anything was lost.
> bool Reader::bound(Inst b, Inst face_inst, bool flip, brep::Face& face, std::uint32_t& lost) {
>   if (!is(b, Ent::FACE_BOUND)) {
>     diag(
>         Severity::Error, "step.unexpected_type", b,
>         label(b) + " stands where a bound of face #" + std::to_string(id(face_inst)) + " is needed",
>         std::string(kNoBound));
>     reported(b);
>     ++lost;
>     return false;
>   }
>   const Inst loop = follow(b, a_.bound, kNoBound);
>   if (loop == kNoInst) {
>     ++lost;
>     return false;
>   }
>   bool orientation = true;
>   if (!flag(get(b, a_.bound_orientation), orientation)) {
>     diag(Severity::Error, "step.invalid_instance", b,
>          label(b) + " does not say which way round its loop runs", std::string(kNoBound));
>     reported(b);
>     ++lost;
>     return false;
>   }
>   brep::Loop out;
>   if (is(loop, Ent::VERTEX_LOOP)) {
>     const Inst v = follow(loop, a_.loop_vertex, kNoBound);
>     const std::uint32_t index = v == kNoInst ? kFailed : vertex(v);
>     if (index == kFailed) {
>       reported(loop);
>       reported(b);
>       ++lost;
>       return false;
>     }
>     out.vertex = index;
>     use(loop);
>     use(b);
>     face.loops.push_back(std::move(out));
>     return true;
>   }
>   if (!is(loop, Ent::EDGE_LOOP)) {
>     const bool polygon = is(loop, Ent::POLY_LOOP);
>     diag(polygon ? Severity::Warning : Severity::Error,
>          polygon ? "step.unsupported_loop" : "step.unexpected_type", loop,
>          label(loop) + (polygon ? " is a loop given as a polygon, which is not read"
>                                 : " stands where a loop of edges is needed"),
>          std::string(kNoBound));
>     reported(loop);
>     reported(b);
>     ++lost;
>     return false;
>   }
>   const auto edges = list(get(loop, a_.edge_list));
>   if (edges.empty()) {
>     diag(Severity::Error, "step.invalid_instance", loop, label(loop) + " has no edges",
>          std::string(kNoBound));
>     reported(loop);
>     reported(b);
>     ++lost;
>     return false;
>   }
>   std::uint32_t lost_here = 0;
>   out.coedges.reserve(edges.size());
>   for (const Value& v : edges) {
>     if (stopped()) {
>       ++lost_here;
>       break;
>     }
>     const Inst oe = follow_item(loop, a_.edge_list, v, kNoBound);
>     if (oe == kNoInst) {
>       ++lost_here;
>       continue;
>     }
>     if (!is(oe, Ent::ORIENTED_EDGE)) {
>       diag(Severity::Error, "step.unexpected_type", oe,
>            label(oe) + " stands where an oriented edge is needed", std::string(kNoBound));
>       reported(oe);
>       ++lost_here;
>       continue;
>     }
>     const Inst e = follow(oe, a_.edge_element, kNoBound);
>     if (e == kNoInst) {
>       ++lost_here;
>       continue;
>     }
>     bool forward = true;
>     if (!flag(get(oe, a_.edge_orientation), forward)) {
>       diag(Severity::Error, "step.invalid_instance", oe,
>            label(oe) + " does not say which way it runs along its edge", std::string(kNoBound));
>       reported(oe);
>       ++lost_here;
>       continue;
>     }
>     const std::uint32_t index = edge(e);
>     if (index == kFailed) {
>       reported(oe);  // the edge said why
>       ++lost_here;
>       continue;
>     }
>     use(oe);
>     out.coedges.push_back({index, !forward});
>   }
>   // A bound that is written against its loop, or a shell that is turned inside out, reverses the
>   // loop. Both together leave it as it is.
>   if ((!orientation) != flip) {
>     std::reverse(out.coedges.begin(), out.coedges.end());
>     for (brep::CoEdge& ce : out.coedges) ce.reversed = !ce.reversed;
>   }
>   if (lost_here != 0) {
>     lost += lost_here;
>     reported(loop);
>     reported(b);
>   } else {
>     use(loop);
>     use(b);
>   }
>   if (!out.coedges.empty()) face.loops.push_back(std::move(out));
>   return lost_here == 0;
> }
>
> // Stands in for a face the shell refers to and that cannot be read, so that the shell is known
> // to be incomplete.
> void Reader::missing_face(brep::Shell& shell) {
>   brep::Face f;
>   f.surface = placeholder_surface(brep::SurfaceKind::Unsupported, kNoInst);
>   f.complete = false;
>   part_->model.faces.push_back(std::move(f));
>   shell.faces.push_back(static_cast<std::uint32_t>(part_->model.faces.size() - 1));
> }
>
> void Reader::face(Inst f, bool flip, brep::Shell& shell) {
>   if (!is(f, Ent::FACE_SURFACE)) {
>     std::string_view what;
>     const bool recognized = role(f, &what) == Role::Unsupported;
>     diag(recognized ? Severity::Warning : Severity::Error,
>          recognized ? "step.unsupported_content" : "step.unexpected_type", f,
>          label(f) + (recognized ? " (" + std::string(what) + ") is a face of a shell"
>                                 : " stands where a face with a surface is needed"),
>          std::string(kNoFace));
>     reported(f);
>     missing_face(shell);
>     part_->model.faces.back().source = src(f);
>     return;
>   }
>   brep::Face out;
>   out.source = src(f);
>   out.name = std::string(text(get(f, a_.item_name)));
>   bool same = true;
>   bool sense_known = flag(get(f, a_.face_same_sense), same);
>   out.same_sense = same != flip;
>   out.surface = surface(f);
>   std::uint32_t lost = 0;
>   const auto bounds = list(get(f, a_.face_bounds));
>   out.loops.reserve(bounds.size());
>   for (const Value& v : bounds) {
>     if (stopped()) {
>       ++lost;
>       break;
>     }
>     const Inst b = follow_item(f, a_.face_bounds, v, kNoBound);
>     if (b == kNoInst) {
>       ++lost;
>       continue;
>     }
>     bound(b, f, flip, out, lost);
>   }
>   const char* fault = nullptr;
>   if (!sense_known) {
>     fault = " does not say whether its normal is that of its surface or the opposite";
>   } else if (bounds.empty()) {
>     // A whole sphere or a whole torus needs no boundary. Anything else does.
>     const brep::SurfaceKind kind = part_->model.surfaces[out.surface].kind;
>     if (kind != brep::SurfaceKind::Sphere && kind != brep::SurfaceKind::Torus) {
>       fault = " has no boundary, and its surface is not a whole sphere or torus";
>     }
>   }
>   if (fault != nullptr) {
>     diag(Severity::Error, "step.invalid_instance", f, label(f) + fault,
>          "the face is kept as an incomplete one, so its shell is not closed");
>     out.complete = false;
>     reported(f);
>   }
>   if (lost != 0) {
>     diag(Severity::Error, "step.incomplete_face", f,
>          label(f) + " lost " + std::to_string(lost) +
>              " part(s) of its boundary that could not be read",
>          "the face is kept without them, so its shell is not closed");
>     out.complete = false;
>     reported(f);
>   }
>   use(f);
>   part_->model.faces.push_back(std::move(out));
>   shell.faces.push_back(static_cast<std::uint32_t>(part_->model.faces.size() - 1));
> }
>
> // Reads a shell into `solid`. `s` is a closed shell, or an oriented one that refers to it. Returns
> // false, having reported why, when there is no shell to read.
> bool Reader::shell(Inst s, bool is_void, brep::Solid& solid) {
>   constexpr std::string_view effect = "the shell cannot be used";
>   bool flip = false;
>   Inst cs = s;
>   if (is(s, Ent::ORIENTED_CLOSED_SHELL)) {
>     cs = follow(s, a_.closed_shell_element, effect);
>     if (cs == kNoInst) return false;
>     bool orientation = true;
>     if (!flag(get(s, a_.shell_orientation), orientation)) {
>       diag(Severity::Error, "step.invalid_instance", s,
>            label(s) + " does not say whether it turns its shell inside out", std::string(effect));
>       reported(s);
>       return false;
>     }
>     flip = !orientation;
>   }
>   if (!is(cs, Ent::CLOSED_SHELL) || is(cs, Ent::ORIENTED_CLOSED_SHELL)) {
>     diag(Severity::Error, "step.unexpected_type", cs,
>          label(cs) + " stands where a closed shell is needed", std::string(effect));
>     reported(cs);
>     if (cs != s) unusable(s, a_.closed_shell_element, cs, effect);
>     return false;
>   }
>   brep::Shell out;
>   out.is_void = is_void;
>   out.source = src(cs);
>   const auto faces = list(get(cs, a_.cfs_faces));
>   out.faces.reserve(faces.size());
>   for (const Value& v : faces) {
>     if (stopped()) break;
>     const Inst f = follow_item(cs, a_.cfs_faces, v, kNoFace);
>     if (f == kNoInst) {
>       missing_face(out);
>     } else {
>       face(f, flip, out);
>     }
>   }
>   use(cs);
>   use(s);
>   solid.shells.push_back(std::move(out));
>   return true;
> }
>
> void Reader::solid(Inst s) {
>   brep::Solid out;
>   out.name = std::string(text(get(s, a_.item_name)));
>   out.source = src(s);
>   const Inst outer = follow(s, a_.outer, kNoSolid);
>   if (outer == kNoInst) return;
>   if (!shell(outer, false, out)) {
>     unusable(s, a_.outer, outer, kNoSolid);
>     return;
>   }
>   if (is(s, Ent::BREP_WITH_VOIDS)) {
>     constexpr std::string_view effect =
>         "the solid is kept with an empty shell in place of this cavity, so it is not closed";
>     for (const Value& v : list(get(s, a_.voids))) {
>       if (stopped()) break;
>       const Inst vs = follow_item(s, a_.voids, v, effect);
>       if (vs != kNoInst && shell(vs, true, out)) continue;
>       // A cavity that cannot be read must not vanish: the solid would come out filled.
>       brep::Shell empty;
>       empty.is_void = true;
>       if (vs != kNoInst) empty.source = src(vs);
>       out.shells.push_back(std::move(empty));
>     }
>   }
>   part_->model.solids.push_back(std::move(out));
>   use(s);
> }
>
> }  // namespace fg::step
> ```
<!-- context:end -->

## Connections
- [[One static library, fieldgeom, with sources grouped by module; the layering test, not separate targets, checks which module may include which]] - `references` [EXTRACTED]
- [[P1.6 geometry and topology into brepModel]] - `implements` [INFERRED]
- [[Readerbound()]] - `contains` [EXTRACTED]
- [[Readeredge()]] - `contains` [EXTRACTED]
- [[Readerface()]] - `contains` [EXTRACTED]
- [[Readermissing_face()]] - `contains` [EXTRACTED]
- [[Readerset_range()]] - `contains` [EXTRACTED]
- [[Readershell()]] - `contains` [EXTRACTED]
- [[Readersolid()]] - `contains` [EXTRACTED]
- [[Readervertex()]] - `contains` [EXTRACTED]
- [[algorithm]] - `imports` [EXTRACTED]
- [[brepcheck.h]] - `imports` [EXTRACTED]
- [[cmath]] - `imports` [EXTRACTED]
- [[reader_impl.h]] - `imports` [EXTRACTED]
- [[tessellate.h]] - `imports` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_169
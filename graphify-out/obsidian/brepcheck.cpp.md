---
source_file: "src/brep/check.cpp"
type: "code"
community: "Community 117"
location: "L1"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_117
---

# brep/check.cpp

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

File [src/brep/check.cpp](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/check.cpp) · 447 lines

Recent commits:

- 2026-12-08 · `596a825f1` · Freeform faces: B-spline surfaces and surfaces of revolution and extrusion get exact-bound distances
- 2026-12-06 · `570d8c8fa` · brep: brep.gap says between which two entities the widest gap is
- 2026-12-06 · `4be2b1e89` · step, brep: read hyperbolas and parabolas, read B-spline edge curves as known geometry
- 2026-12-03 · `db82070d0` · P1 (in progress): STEP reader, B-rep checks and importer interface

> [!abstract]- Full source (447 lines)
> ```cpp
> #include "fieldgeom/brep/check.h"
>
> #include <algorithm>
> #include <charconv>
> #include <cmath>
> #include <numeric>
> #include <string>
>
> #include "fieldgeom/brep/patch.h"
> #include "fieldgeom/brep/tessellate.h"
>
> namespace fg::brep {
> namespace {
>
> constexpr double kTwoPi = 6.283185307179586476925286766559;
>
> std::string number(double v) {
>   char buf[32];
>   const auto r = std::to_chars(buf, buf + sizeof buf, v);
>   return std::string(buf, r.ptr);
> }
>
> std::string ref(const SourceRef& s) {
>   return s.entity_id == 0 ? std::string("(no id)") : "#" + std::to_string(s.entity_id);
> }
>
> // Working arrays shared by the shells of one model, reset after each shell through the lists of
> // what was touched, so that a model with many small shells costs no more than its size.
> struct Scratch {
>   std::vector<std::uint32_t> uses;        // per edge
>   std::vector<std::uint32_t> forward;     // per edge: uses in the edge's own direction
>   std::vector<std::uint32_t> first_face;  // per edge: local index of the first face using it
>   std::vector<std::uint8_t> vertex_seen;
>   std::vector<std::uint32_t> touched_edges;
>   std::vector<std::uint32_t> touched_vertices;
>   std::vector<std::uint32_t> parent;  // union-find over the faces of the shell
>
>   std::uint32_t find(std::uint32_t a) {
>     while (parent[a] != a) {
>       parent[a] = parent[parent[a]];
>       a = parent[a];
>     }
>     return a;
>   }
> };
>
> bool valid(const Model& m, const CoEdge& ce) { return ce.edge < m.edges.size(); }
>
> ShellCheck check_shell(Model& m, Shell& shell, Scratch& s, Diagnostics& diags) {
>   ShellCheck out;
>   out.faces = static_cast<std::uint32_t>(shell.faces.size());
>   s.parent.resize(shell.faces.size());
>   std::iota(s.parent.begin(), s.parent.end(), 0u);
>   std::int64_t chi_extra = 0;
>   auto see_vertex = [&](std::uint32_t v) {
>     if (v < m.vertices.size() && !s.vertex_seen[v]) {
>       s.vertex_seen[v] = 1;
>       s.touched_vertices.push_back(v);
>     }
>   };
>   for (std::uint32_t local = 0; local < shell.faces.size(); ++local) {
>     const std::uint32_t fi = shell.faces[local];
>     if (fi >= m.faces.size()) continue;
>     const Face& face = m.faces[fi];
>     if (!face.complete) ++out.incomplete_faces;
>     bool has_edges = false;
>     for (const Loop& loop : face.loops) {
>       ++out.loops;
>       if (loop.coedges.empty()) {
>         see_vertex(loop.vertex);
>         continue;
>       }
>       has_edges = true;
>       bool open = false;
>       for (std::size_t k = 0; k < loop.coedges.size(); ++k) {
>         const CoEdge& ce = loop.coedges[k];
>         const CoEdge& next = loop.coedges[(k + 1) % loop.coedges.size()];
>         if (!valid(m, ce)) {
>           open = true;
>           continue;
>         }
>         const Edge& e = m.edges[ce.edge];
>         if (valid(m, next)) {
>           const Edge& en = m.edges[next.edge];
>           const std::uint32_t end = ce.reversed ? e.v0 : e.v1;
>           const std::uint32_t start = next.reversed ? en.v1 : en.v0;
>           open = open || end != start;
>         } else {
>           open = true;
>         }
>         see_vertex(e.v0);
>         see_vertex(e.v1);
>         if (s.uses[ce.edge] == 0) {
>           s.touched_edges.push_back(ce.edge);
>           s.first_face[ce.edge] = local;
>         } else {
>           s.parent[s.find(local)] = s.find(s.first_face[ce.edge]);
>         }
>         ++s.uses[ce.edge];
>         if (!ce.reversed) ++s.forward[ce.edge];
>       }
>       if (open && face.complete) {
>         ++out.open_loops;
>         diags.add(Severity::Error, "brep.open_loop", face.source, 0,
>                   "a loop of face " + ref(face.source) +
>                       " does not close: its edges do not join "
>                       "end to start",
>                   "the face has no well-defined boundary there, and the solid is not closed");
>       }
>     }
>     if (!has_edges && face.surface < m.surfaces.size() &&
>         m.surfaces[face.surface].kind == SurfaceKind::Torus) {
>       chi_extra -= 2;  // a whole torus as one face has a handle of its own
>     }
>   }
>   out.edges = static_cast<std::uint32_t>(s.touched_edges.size());
>   out.vertices = static_cast<std::uint32_t>(s.touched_vertices.size());
>   for (std::uint32_t e : s.touched_edges) {
>     const std::uint32_t n = s.uses[e];
>     const std::uint32_t f = s.forward[e];
>     const SourceRef& src = m.edges[e].source;
>     if (n == 1) {
>       ++out.boundary_edges;
>       diags.add(Severity::Error, "brep.boundary_edge", src, 0,
>                 "edge " + ref(src) + " is used by one face only",
>                 "the shell has a hole along this edge");
>     } else if (n > 2) {
>       ++out.nonmanifold_edges;
>       diags.add(Severity::Error, "brep.nonmanifold_edge", src, 0,
>                 "edge " + ref(src) + " is used " + std::to_string(n) + " times",
>                 "more than two faces meet here: inside and outside are not defined near it");
>     } else if (f != 1) {
>       ++out.misoriented_edges;
>       diags.add(Severity::Error, "brep.misoriented_edge", src, 0,
>                 "edge " + ref(src) + " is used twice in the same direction",
>                 "the two faces that meet here disagree about which side is outside");
>     }
>     s.uses[e] = 0;
>     s.forward[e] = 0;
>   }
>   for (std::uint32_t v : s.touched_vertices) s.vertex_seen[v] = 0;
>   s.touched_edges.clear();
>   s.touched_vertices.clear();
>   for (std::uint32_t local = 0; local < shell.faces.size(); ++local) {
>     if (s.find(local) == local) ++out.pieces;
>   }
>   out.closed = out.open_loops == 0 && out.boundary_edges == 0 && out.nonmanifold_edges == 0 &&
>                out.misoriented_edges == 0 && out.incomplete_faces == 0 && out.faces > 0;
>   shell.closed = out.closed;
>   if (!out.closed) {
>     std::string what;
>     auto part = [&](std::uint32_t n, const char* one) {
>       if (n == 0) return;
>       if (!what.empty()) what += ", ";
>       what += std::to_string(n) + " " + one;
>     };
>     part(out.boundary_edges, "edge(s) used once");
>     part(out.nonmanifold_edges, "edge(s) used more than twice");
>     part(out.misoriented_edges, "edge(s) used twice in the same direction");
>     part(out.open_loops, "loop(s) that do not close");
>     part(out.incomplete_faces, "face(s) that could not be read in full");
>     if (out.faces == 0) what = "it has no face";
>     diags.add(Severity::Error, "brep.shell_not_closed", shell.source, 0,
>               "shell " + ref(shell.source) + " is not a closed surface: " + what,
>               "inside and outside are not defined for this solid");
>     return out;
>   }
>   // V - E + 2F - L = 2 (pieces - handles), for faces without handles of their own.
>   const std::int64_t chi =
>       static_cast<std::int64_t>(out.vertices) - out.edges + 2ll * out.faces - out.loops + chi_extra;
>   const std::int64_t twice = 2ll * out.pieces - chi;
>   if (twice >= 0 && twice % 2 == 0) {
>     out.genus = static_cast<std::int32_t>(twice / 2);
>   } else {
>     diags.add(Severity::Warning, "brep.euler", shell.source, 0,
>               "the counts of shell " + ref(shell.source) + " (" + std::to_string(out.vertices) +
>                   " vertices, " + std::to_string(out.edges) + " edges, " +
>                   std::to_string(out.faces) + " faces, " + std::to_string(out.loops) +
>                   " loops) do not describe a closed surface with a whole number of handles",
>               "the number of handles is not reported for it");
>   }
>   if (out.pieces > 1) {
>     diags.add(Severity::Warning, "brep.shell_in_pieces", shell.source, 0,
>               "shell " + ref(shell.source) + " consists of " + std::to_string(out.pieces) +
>                   " separate closed surfaces",
>               "it is read as written");
>   }
>   return out;
> }
>
> // Twice the area enclosed by the loops of a planar face, seen from the side its normal points to.
> // Positive when the loops run with the face on their left. False when it cannot be computed.
> bool planar_area(const Model& m, const Face& face, double& twice_area) {
>   const Surface& plane = m.surfaces[face.surface];
>   twice_area = 0.0;
>   bool any = false;
>   for (const Loop& loop : face.loops) {
>     double first_u = 0.0, first_v = 0.0, prev_u = 0.0, prev_v = 0.0;
>     bool have = false;
>     for (const CoEdge& ce : loop.coedges) {
>       if (!valid(m, ce)) return false;
>       const Edge& e = m.edges[ce.edge];
>       const int steps = steps_along(m, e);
>       if (steps == 0) return false;
>       const double from = ce.reversed ? e.t1 : e.t0;
>       const double to = ce.reversed ? e.t0 : e.t1;
>       for (int k = 0; k < steps; ++k) {
>         Vec3 p;
>         if (!point_on(m, e, from + (to - from) * k / steps, p) || !is_finite(p)) return false;
>         const Vec3 d = p - plane.frame.origin;
>         const double u = dot(d, plane.frame.x);
>         const double v = dot(d, plane.frame.y);
>         if (have) {
>           twice_area += prev_u * v - u * prev_v;
>         } else {
>           first_u = u;
>           first_v = v;
>           have = true;
>         }
>         prev_u = u;
>         prev_v = v;
>       }
>     }
>     if (have) {
>       twice_area += prev_u * first_v - first_u * prev_v;
>       any = true;
>     }
>   }
>   if (!face.same_sense) twice_area = -twice_area;
>   return any;
> }
>
> }  // namespace
>
> Vec3 point_at(const Curve& c, double t) noexcept {
>   switch (c.kind) {
>     case CurveKind::Line:
>       return c.frame.origin + t * c.frame.x;
>     case CurveKind::Circle:
>       return c.frame.origin + (c.params[0] * std::cos(t)) * c.frame.x +
>              (c.params[0] * std::sin(t)) * c.frame.y;
>     case CurveKind::Ellipse:
>       return c.frame.origin + (c.params[0] * std::cos(t)) * c.frame.x +
>              (c.params[1] * std::sin(t)) * c.frame.y;
>     case CurveKind::Hyperbola: {
>       const double down = 1.0 - t * t;
>       return c.frame.origin + (c.params[0] * (1.0 + t * t) / down) * c.frame.x +
>              (2.0 * c.params[1] * t / down) * c.frame.y;
>     }
>     case CurveKind::Parabola:
>       return c.frame.origin + (c.params[0] * t * t) * c.frame.x +
>              (2.0 * c.params[0] * t) * c.frame.y;
>     default:
>       return c.frame.origin;
>   }
> }
>
> double parameter_of(const Curve& c, Vec3 p) noexcept {
>   const Vec3 d = p - c.frame.origin;
>   switch (c.kind) {
>     case CurveKind::Line:
>       return dot(d, c.frame.x);
>     case CurveKind::Circle:
>       return std::atan2(dot(d, c.frame.y), dot(d, c.frame.x));
>     case CurveKind::Ellipse: {
>       const double a = c.params[0];
>       const double b = c.params[1];
>       const double x = dot(d, c.frame.x);
>       const double y = dot(d, c.frame.y);
>       double t = std::atan2(y / b, x / a);
>       // The angle above is exact for a point on the ellipse. For a point beside it, a few
>       // Newton steps move to the foot of the perpendicular.
>       for (int i = 0; i < 4; ++i) {
>         const double ex = a * std::cos(t);
>         const double ey = b * std::sin(t);
>         const double dx = -a * std::sin(t);
>         const double dy = b * std::cos(t);
>         const double f = (ex - x) * dx + (ey - y) * dy;
>         const double df = dx * dx + dy * dy - (ex - x) * ex - (ey - y) * ey;
>         if (!(df > 0.0)) break;
>         const double step = f / df;
>         if (!(std::fabs(step) < 1.0)) break;
>         t -= step;
>       }
>       if (t > kTwoPi / 2) t -= kTwoPi;
>       if (t <= -kTwoPi / 2) t += kTwoPi;
>       return t;
>     }
>     case CurveKind::Hyperbola: {
>       // With s = sinh(u) = y / b: tanh(u / 2) = s / (1 + cosh(u)).
>       const double s = dot(d, c.frame.y) / c.params[1];
>       return s / (1.0 + std::sqrt(1.0 + s * s));
>     }
>     case CurveKind::Parabola:
>       return dot(d, c.frame.y) / (2.0 * c.params[0]);
>     default:
>       return 0.0;
>   }
> }
>
> double distance_to(const Surface& s, Vec3 p) noexcept {
>   const Vec3 d = p - s.frame.origin;
>   const double h = dot(d, s.frame.z);
>   switch (s.kind) {
>     case SurfaceKind::Plane:
>       return std::fabs(h);
>     case SurfaceKind::Sphere:
>       return std::fabs(norm(d) - s.params[0]);
>     case SurfaceKind::Cylinder:
>       return std::fabs(norm(d - h * s.frame.z) - s.params[0]);
>     case SurfaceKind::Cone: {
>       // In the half plane (distance from the axis, height) the cone is two straight lines.
>       const double rho = norm(d - h * s.frame.z);
>       const double ca = std::cos(s.params[1]);
>       const double sa = std::sin(s.params[1]);
>       const double d1 = std::fabs((rho - s.params[0]) * ca - h * sa);
>       const double d2 = std::fabs((rho + s.params[0]) * ca + h * sa);
>       return std::min(d1, d2);
>     }
>     case SurfaceKind::Torus: {
>       const double rho = norm(d - h * s.frame.z) - s.params[0];
>       return std::fabs(std::sqrt(rho * rho + h * h) - s.params[1]);
>     }
>     default:
>       return 0.0;
>   }
> }
>
> ModelCheck check(Model& model, double stated_tolerance, Diagnostics& diags) {
>   ModelCheck out;
>   for (const Vertex& v : model.vertices) {
>     if (!out.has_extent) {
>       out.extent_min = out.extent_max = v.point;
>       out.has_extent = true;
>       continue;
>     }
>     out.extent_min = {std::min(out.extent_min.x, v.point.x), std::min(out.extent_min.y, v.point.y),
>                       std::min(out.extent_min.z, v.point.z)};
>     out.extent_max = {std::max(out.extent_max.x, v.point.x), std::max(out.extent_max.y, v.point.y),
>                       std::max(out.extent_max.z, v.point.z)};
>   }
>   const Vec3 size = out.has_extent ? out.extent_max - out.extent_min : Vec3{};
>   const double area_noise = 1e-12 * (dot(size, size) + 1.0);
>
>   Scratch scratch;
>   scratch.uses.assign(model.edges.size(), 0);
>   scratch.forward.assign(model.edges.size(), 0);
>   scratch.first_face.assign(model.edges.size(), 0);
>   scratch.vertex_seen.assign(model.vertices.size(), 0);
>   std::vector<std::uint32_t> edge_stamp(model.edges.size(), 0);
>   std::uint32_t stamp = 0;
>
>   for (Solid& solid : model.solids) {
>     SolidCheck sc;
>     ++stamp;
>     // Where the largest gap of this solid was measured, for the message.
>     std::string worst;
>     for (Shell& shell : solid.shells) {
>       sc.shells.push_back(check_shell(model, shell, scratch, diags));
>       for (std::uint32_t fi : shell.faces) {
>         if (fi >= model.faces.size()) continue;
>         const Face& face = model.faces[fi];
>         const bool has_surface = face.surface < model.surfaces.size();
>         const SurfaceKind kind =
>             has_surface ? model.surfaces[face.surface].kind : SurfaceKind::Unsupported;
>         ++sc.faces_by_kind[static_cast<int>(kind)];
>         // A freeform surface is measured as a whole, without the face's boundary.
>         PatchFace whole;
>         PatchSurface patches;
>         const bool freeform = has_surface && !is_exact(kind) &&
>                               is_freeform(model, model.surfaces[face.surface]) &&
>                               patches_of(model, face, patches) == nullptr &&
>                               whole.build(std::move(patches), 1.0, {}, 0.0) == nullptr;
>         const bool exact_surface = (has_surface && is_exact(kind)) || freeform;
>         const auto off = [&](Vec3 p) {
>           return freeform ? whole.nearest_untrimmed(p).hi
>                           : distance_to(model.surfaces[face.surface], p);
>         };
>         for (const Loop& loop : face.loops) {
>           // A gap that is not a number is no measurement: it is left out.
>           const auto gap = [&](double g, const char* first, const SourceRef& a, const char* second,
>                                const SourceRef& b) {
>             if (g > sc.measured_tolerance && std::isfinite(g)) {
>               sc.measured_tolerance = g;
>               worst =
>                   std::string("between ") + first + " " + ref(a) + " and " + second + " " + ref(b);
>             }
>           };
>           if (loop.coedges.empty() && loop.vertex < model.vertices.size() && exact_surface) {
>             const Vertex& alone = model.vertices[loop.vertex];
>             gap(off(alone.point), "vertex", alone.source, "the surface of face", face.source);
>           }
>           for (const CoEdge& ce : loop.coedges) {
>             if (!valid(model, ce)) continue;
>             const Edge& e = model.edges[ce.edge];
>             const bool has_curve = e.curve < model.curves.size();
>             const CurveKind ck = has_curve ? model.curves[e.curve].kind : CurveKind::Unsupported;
>             const int steps = steps_along(model, e);
>             if (edge_stamp[ce.edge] != stamp) {
>               edge_stamp[ce.edge] = stamp;
>               ++sc.edges_by_kind[static_cast<int>(ck)];
>               Vec3 start, end;
>               if (steps != 0 && e.v0 < model.vertices.size() && e.v1 < model.vertices.size() &&
>                   point_on(model, e, e.t0, start) && point_on(model, e, e.t1, end)) {
>                 gap(norm(start - model.vertices[e.v0].point), "the curve of edge", e.source,
>                     "its first vertex", model.vertices[e.v0].source);
>                 gap(norm(end - model.vertices[e.v1].point), "the curve of edge", e.source,
>                     "its second vertex", model.vertices[e.v1].source);
>               }
>             }
>             if (steps == 0 || !exact_surface) {
>               ++sc.unmeasured;
>               continue;
>             }
>             for (int k = 0; k <= steps; ++k) {
>               Vec3 p;
>               if (point_on(model, e, e.t0 + (e.t1 - e.t0) * k / steps, p)) {
>                 gap(off(p), "the curve of edge", e.source, "the surface of face", face.source);
>               }
>             }
>           }
>         }
>         if (kind == SurfaceKind::Plane && face.complete) {
>           double twice_area = 0.0;
>           if (planar_area(model, face, twice_area) && twice_area < -area_noise) {
>             diags.add(Severity::Warning, "brep.face_orientation", face.source, 0,
>                       "the loops of planar face " + ref(face.source) +
>                           " run the wrong way round for its normal",
>                       "the face is read as written. Its solid may come out inside out");
>           }
>         }
>       }
>     }
>     if (stated_tolerance >= 0.0 && sc.measured_tolerance > stated_tolerance) {
>       diags.add(Severity::Warning, "brep.gap", solid.source, 0,
>                 "the largest gap in solid " + ref(solid.source) + " is " +
>                     number(sc.measured_tolerance) + " mm, more than the " +
>                     number(stated_tolerance) + " mm the file states. It is " + worst,
>                 "results are trusted only to the measured gap");
>     }
>     out.measured_tolerance = std::max(out.measured_tolerance, sc.measured_tolerance);
>     out.solids.push_back(std::move(sc));
>   }
>   return out;
> }
>
> }  // namespace fg::brep
> ```
<!-- context:end -->

## Connections
- [[E10 brep.gap says between which two entities the widest gap of a solid is]] - `rationale_for` [INFERRED]
- [[One static library, fieldgeom, with sources grouped by module; the layering test, not separate targets, checks which module may include which]] - `references` [EXTRACTED]
- [[Scratch_2]] - `contains` [EXTRACTED]
- [[algorithm]] - `imports` [EXTRACTED]
- [[charconv]] - `imports` [EXTRACTED]
- [[check_2]] - `imports` [EXTRACTED]
- [[check()]] - `contains` [EXTRACTED]
- [[check_shell()]] - `contains` [EXTRACTED]
- [[cmath]] - `imports` [EXTRACTED]
- [[distance_to()]] - `contains` [EXTRACTED]
- [[number()]] - `contains` [EXTRACTED]
- [[numeric]] - `imports` [EXTRACTED]
- [[parameter_of()]] - `contains` [EXTRACTED]
- [[patch.h]] - `imports` [EXTRACTED]
- [[planar_area()]] - `contains` [EXTRACTED]
- [[point_at()_1]] - `contains` [EXTRACTED]
- [[ref()]] - `contains` [EXTRACTED]
- [[string_103]] - `imports` [EXTRACTED]
- [[tessellate.h]] - `imports` [EXTRACTED]
- [[valid()]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_117
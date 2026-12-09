---
source_file: "src/brep/check.cpp"
type: "code"
community: "Community 284"
location: "L1"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_284
---

# brep/check.cpp

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

File [src/brep/check.cpp](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/check.cpp) · 683 lines

Recent commits:

- 2026-12-09 · `4d1b40515` · Bound each answer by the gaps of the faces near it (viewer fixes, item 5)
- 2026-12-08 · `835fad907` · Reader: solids that touch themselves, corners written twice and loops written the wrong way round
- 2026-12-08 · `596a825f1` · Freeform faces: B-spline surfaces and surfaces of revolution and extrusion get exact-bound distances
- 2026-12-06 · `570d8c8fa` · brep: brep.gap says between which two entities the widest gap is
- 2026-12-06 · `4be2b1e89` · step, brep: read hyperbolas and parabolas, read B-spline edge curves as known geometry
- 2026-12-03 · `db82070d0` · P1 (in progress): STEP reader, B-rep checks and importer interface

> [!abstract]- Full source (683 lines)
> ```cpp
> #include "fieldgeom/brep/check.h"
>
> #include <algorithm>
> #include <charconv>
> #include <cmath>
> #include <limits>
> #include <numeric>
> #include <string>
> #include <utility>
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
>     } else if (n > 2 && 2 * f == n) {
>       ++out.shared_edges;
>       diags.add(Severity::Warning, "brep.shared_edge", src, 0,
>                 "edge " + ref(src) + " is used " + std::to_string(n) +
>                     " times, half of them each way: the solid touches itself along it",
>                 "it is read as written. Along this edge it has no thickness, or no gap");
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
>   // V - E + 2F - L = 2 (pieces - handles), for faces without handles of their own. Where the
>   // surface touches itself, vertices and edges that are two in the surface count as one.
>   const std::int64_t chi =
>       static_cast<std::int64_t>(out.vertices) - out.edges + 2ll * out.faces - out.loops + chi_extra;
>   const std::int64_t twice = 2ll * out.pieces - chi;
>   if (out.shared_edges != 0) {
>     out.genus = -1;
>   } else if (twice >= 0 && twice % 2 == 0) {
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
> // A file may write one corner twice, as two vertices at the same place. Where a loop comes to the
> // one and goes on from the other, they are made one. The place may differ by rounding only.
> void join_vertices(Model& m, Diagnostics& diags) {
>   std::vector<std::uint32_t> one(m.vertices.size());
>   std::iota(one.begin(), one.end(), 0u);
>   const auto find = [&one](std::uint32_t v) {
>     while (one[v] != v) v = one[v] = one[one[v]];
>     return v;
>   };
>   bool any = false;
>   for (const Face& face : m.faces) {
>     for (const Loop& loop : face.loops) {
>       for (std::size_t k = 0; k < loop.coedges.size(); ++k) {
>         const CoEdge& ce = loop.coedges[k];
>         const CoEdge& next = loop.coedges[(k + 1) % loop.coedges.size()];
>         if (!valid(m, ce) || !valid(m, next)) continue;
>         std::uint32_t a = ce.reversed ? m.edges[ce.edge].v0 : m.edges[ce.edge].v1;
>         std::uint32_t b = next.reversed ? m.edges[next.edge].v1 : m.edges[next.edge].v0;
>         if (a >= one.size() || b >= one.size()) continue;
>         a = find(a);
>         b = find(b);
>         const Vec3 at = m.vertices[a].point;
>         if (a == b || !(norm(m.vertices[b].point - at) <= 1e-9 * (1.0 + norm(at)))) continue;
>         one[std::max(a, b)] = std::min(a, b);
>         any = true;
>         diags.add(Severity::Warning, "brep.coincident_vertices", face.source, 0,
>                   "a loop of face " + ref(face.source) + " comes to vertex " +
>                       ref(m.vertices[a].source) + " and goes on from vertex " +
>                       ref(m.vertices[b].source) + ", which is at the same place",
>                   "they are read as one vertex");
>       }
>     }
>   }
>   if (!any) return;
>   for (Edge& e : m.edges) {
>     if (e.v0 < one.size()) e.v0 = find(e.v0);
>     if (e.v1 < one.size()) e.v1 = find(e.v1);
>   }
>   for (Face& face : m.faces) {
>     for (Loop& loop : face.loops) {
>       if (loop.vertex < one.size()) loop.vertex = find(loop.vertex);
>     }
>   }
> }
>
> // Is an edge of the shell used twice, both times in the same direction?
> bool any_same_way(const Model& m, const Shell& shell, Scratch& s) {
>   for (const std::uint32_t fi : shell.faces) {
>     if (fi >= m.faces.size()) continue;
>     for (const Loop& loop : m.faces[fi].loops) {
>       for (const CoEdge& ce : loop.coedges) {
>         if (!valid(m, ce)) continue;
>         if (s.uses[ce.edge]++ == 0) s.touched_edges.push_back(ce.edge);
>         if (!ce.reversed) ++s.forward[ce.edge];
>       }
>     }
>   }
>   bool any = false;
>   for (const std::uint32_t e : s.touched_edges) {
>     any = any || (s.uses[e] == 2 && s.forward[e] != 1);
>     s.uses[e] = 0;
>     s.forward[e] = 0;
>   }
>   s.touched_edges.clear();
>   return any;
> }
>
> // Two loops that share an edge agree when they run along it in opposite directions. A loop on a
> // sphere or a torus bounds two pieces of it, and its direction alone says which of them is the
> // face, so nothing about the face itself shows that the direction is wrong. Such loops are turned
> // round when they run against every other loop they meet, and those lie on surfaces that leave them
> // no choice, among them a plane whose loops fit its normal. Where both sides of a disagreement
> // could turn, or neither, nothing is changed. Returns how many loops were turned.
> std::uint32_t turn_loops(Model& m, const Shell& shell, double area_noise, Scratch& s,
>                          Diagnostics& diags) {
>   if (!any_same_way(m, shell, s)) return 0;
>   struct Entry {
>     std::uint32_t face = 0;
>     std::uint32_t loop = 0;
>     bool free = false;
>   };
>   struct Use {
>     std::uint32_t edge = 0;
>     std::uint32_t loop = 0;
>     bool reversed = false;
>   };
>   struct Link {
>     std::uint32_t to = 0;
>     bool agree = false;
>   };
>   std::vector<Entry> loops;
>   std::vector<Use> uses;
>   for (const std::uint32_t fi : shell.faces) {
>     if (fi >= m.faces.size()) continue;
>     const Face& face = m.faces[fi];
>     const SurfaceKind kind =
>         face.surface < m.surfaces.size() ? m.surfaces[face.surface].kind : SurfaceKind::Unsupported;
>     const bool free = face.complete && (kind == SurfaceKind::Sphere || kind == SurfaceKind::Torus);
>     for (std::uint32_t l = 0; l < face.loops.size(); ++l) {
>       for (const CoEdge& ce : face.loops[l].coedges) {
>         if (!valid(m, ce)) continue;
>         uses.push_back({ce.edge, static_cast<std::uint32_t>(loops.size()), ce.reversed});
>       }
>       loops.push_back({fi, l, free});
>     }
>   }
>   std::stable_sort(uses.begin(), uses.end(),
>                    [](const Use& a, const Use& b) { return a.edge < b.edge; });
>   std::vector<std::vector<Link>> links(loops.size());
>   for (std::size_t i = 0; i < uses.size();) {
>     std::size_t end = i + 1;
>     while (end < uses.size() && uses[end].edge == uses[i].edge) ++end;
>     if (end - i == 2) {
>       const Use& a = uses[i];
>       const Use& b = uses[i + 1];
>       links[a.loop].push_back({b.loop, a.reversed != b.reversed});
>       links[b.loop].push_back({a.loop, a.reversed != b.reversed});
>     }
>     i = end;
>   }
>   std::uint32_t turned = 0;
>   std::vector<int> way(loops.size(), -1);  // 0 or 1 for the two directions within a group
>   for (std::uint32_t start = 0; start < loops.size(); ++start) {
>     if (way[start] >= 0) continue;
>     way[start] = 0;
>     std::vector<std::uint32_t> group{start};
>     bool sound = true;
>     bool some[2] = {false, false};
>     bool fixed[2] = {false, false};
>     for (std::size_t k = 0; k < group.size(); ++k) {
>       const std::uint32_t at = group[k];
>       some[way[at]] = true;
>       fixed[way[at]] = fixed[way[at]] || !loops[at].free;
>       for (const Link& link : links[at]) {
>         const int expected = link.agree ? way[at] : 1 - way[at];
>         if (way[link.to] < 0) {
>           way[link.to] = expected;
>           group.push_back(link.to);
>         }
>         sound = sound && way[link.to] == expected;
>       }
>     }
>     if (!sound || !some[0] || !some[1] || fixed[0] == fixed[1]) continue;
>     const int wrong = fixed[0] ? 1 : 0;
>     bool fits = false;
>     for (const std::uint32_t at : group) {
>       const Face& face = m.faces[loops[at].face];
>       double twice_area = 0.0;
>       if (way[at] == wrong || face.surface >= m.surfaces.size() ||
>           m.surfaces[face.surface].kind != SurfaceKind::Plane || !face.complete ||
>           !planar_area(m, face, twice_area)) {
>         continue;
>       }
>       fits = fits || twice_area > area_noise;
>       sound = sound && twice_area >= -area_noise;
>     }
>     if (!sound || !fits) continue;
>     for (const std::uint32_t at : group) {
>       if (way[at] != wrong) continue;
>       Face& face = m.faces[loops[at].face];
>       std::vector<CoEdge>& coedges = face.loops[loops[at].loop].coedges;
>       std::reverse(coedges.begin(), coedges.end());
>       for (CoEdge& ce : coedges) ce.reversed = !ce.reversed;
>       ++turned;
>       diags.add(Severity::Warning, "brep.loop_turned", face.source, 0,
>                 "a loop of face " + ref(face.source) +
>                     " runs the wrong way round: every face next to it says so",
>                 "it is read the other way round. The other way, the face would be the rest of its "
>                 "sphere or torus");
>     }
>   }
>   return turned;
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
>   join_vertices(model, diags);
>
>   Scratch scratch;
>   scratch.uses.assign(model.edges.size(), 0);
>   scratch.forward.assign(model.edges.size(), 0);
>   scratch.first_face.assign(model.edges.size(), 0);
>   scratch.vertex_seen.assign(model.vertices.size(), 0);
>   std::vector<std::uint32_t> edge_stamp(model.edges.size(), 0);
>   std::uint32_t stamp = 0;
>   // The gap of each edge and each vertex. What could not be measured is infinite, and stays so.
>   out.edge_gap.assign(model.edges.size(), 0.0);
>   out.vertex_gap.assign(model.vertices.size(), 0.0);
>   constexpr double kUnmeasured = std::numeric_limits<double>::infinity();
>   const auto keep = [](double& at, double g) {
>     if (std::isfinite(g)) at = std::max(at, g);
>   };
>
>   for (Solid& solid : model.solids) {
>     SolidCheck sc;
>     ++stamp;
>     // Where the largest gap of this solid was measured, for the message.
>     std::string worst;
>     std::vector<std::pair<std::uint32_t, std::uint32_t>> uses;  // (edge, face) of this solid
>     for (Shell& shell : solid.shells) {
>       const std::uint32_t turned = turn_loops(model, shell, area_noise, scratch, diags);
>       sc.shells.push_back(check_shell(model, shell, scratch, diags));
>       sc.shells.back().turned_loops = turned;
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
>           if (loop.coedges.empty() && loop.vertex < model.vertices.size()) {
>             const Vertex& alone = model.vertices[loop.vertex];
>             if (exact_surface) {
>               const double g = off(alone.point);
>               gap(g, "vertex", alone.source, "the surface of face", face.source);
>               keep(out.vertex_gap[loop.vertex], g);
>             } else {
>               out.vertex_gap[loop.vertex] = kUnmeasured;
>             }
>           }
>           for (const CoEdge& ce : loop.coedges) {
>             if (!valid(model, ce)) continue;
>             const Edge& e = model.edges[ce.edge];
>             const bool has_curve = e.curve < model.curves.size();
>             const CurveKind ck = has_curve ? model.curves[e.curve].kind : CurveKind::Unsupported;
>             const int steps = steps_along(model, e);
>             uses.emplace_back(ce.edge, fi);
>             if (edge_stamp[ce.edge] != stamp) {
>               edge_stamp[ce.edge] = stamp;
>               ++sc.edges_by_kind[static_cast<int>(ck)];
>               Vec3 start, end;
>               const bool ends = e.v0 < model.vertices.size() && e.v1 < model.vertices.size();
>               if (steps != 0 && ends && point_on(model, e, e.t0, start) &&
>                   point_on(model, e, e.t1, end)) {
>                 const double g0 = norm(start - model.vertices[e.v0].point);
>                 const double g1 = norm(end - model.vertices[e.v1].point);
>                 gap(g0, "the curve of edge", e.source, "its first vertex",
>                     model.vertices[e.v0].source);
>                 gap(g1, "the curve of edge", e.source, "its second vertex",
>                     model.vertices[e.v1].source);
>                 keep(out.edge_gap[ce.edge], std::max(g0, g1));
>                 keep(out.vertex_gap[e.v0], g0);
>                 keep(out.vertex_gap[e.v1], g1);
>               } else {
>                 out.edge_gap[ce.edge] = kUnmeasured;
>                 if (e.v0 < model.vertices.size()) out.vertex_gap[e.v0] = kUnmeasured;
>                 if (e.v1 < model.vertices.size()) out.vertex_gap[e.v1] = kUnmeasured;
>               }
>             }
>             if (steps == 0 || !exact_surface) {
>               ++sc.unmeasured;
>               out.edge_gap[ce.edge] = kUnmeasured;
>               continue;
>             }
>             for (int k = 0; k <= steps; ++k) {
>               Vec3 p;
>               if (point_on(model, e, e.t0 + (e.t1 - e.t0) * k / steps, p)) {
>                 const double g = off(p);
>                 gap(g, "the curve of edge", e.source, "the surface of face", face.source);
>                 keep(out.edge_gap[ce.edge], g);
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
>     // The loosest edges of the solid, with the faces that use them.
>     std::sort(uses.begin(), uses.end());
>     uses.erase(std::unique(uses.begin(), uses.end()), uses.end());
>     for (std::size_t i = 0; i < uses.size();) {
>       Seam seam;
>       seam.edge = uses[i].first;
>       seam.gap = out.edge_gap[seam.edge];
>       for (int k = 0; i < uses.size() && uses[i].first == seam.edge; ++i) {
>         if (k < 2) seam.faces[k++] = uses[i].second;
>       }
>       if (seam.gap > kSeamFloor && std::isfinite(seam.gap)) sc.loosest.push_back(seam);
>     }
>     const auto looser = [](const Seam& a, const Seam& b) {
>       return a.gap != b.gap ? a.gap > b.gap : a.edge < b.edge;
>     };
>     const std::size_t listed = std::min(sc.loosest.size(), kLoosestSeams);
>     std::partial_sort(sc.loosest.begin(), sc.loosest.begin() + static_cast<std::ptrdiff_t>(listed),
>                       sc.loosest.end(), looser);
>     sc.loosest.resize(listed);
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
- [[any_same_way()]] - `contains` [EXTRACTED]
- [[brepcheck.h]] - `imports` [EXTRACTED]
- [[charconv]] - `imports` [EXTRACTED]
- [[check()]] - `contains` [EXTRACTED]
- [[check_shell()]] - `contains` [EXTRACTED]
- [[cmath]] - `imports` [EXTRACTED]
- [[distance_to()]] - `contains` [EXTRACTED]
- [[join_vertices()]] - `contains` [EXTRACTED]
- [[limits_1]] - `imports` [EXTRACTED]
- [[number()]] - `contains` [EXTRACTED]
- [[numeric]] - `imports` [EXTRACTED]
- [[parameter_of()_1]] - `contains` [EXTRACTED]
- [[patch.h]] - `imports` [EXTRACTED]
- [[planar_area()]] - `contains` [EXTRACTED]
- [[point_at()_2]] - `contains` [EXTRACTED]
- [[ref()]] - `contains` [EXTRACTED]
- [[string_114]] - `imports` [EXTRACTED]
- [[tessellate.h]] - `imports` [EXTRACTED]
- [[turn_loops()]] - `contains` [EXTRACTED]
- [[utility]] - `imports` [EXTRACTED]
- [[valid()]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_284
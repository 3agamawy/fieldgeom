---
source_file: "src/brep/fingerprint_text.cpp"
type: "code"
community: "Community 243"
location: "L1"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_243
---

# fingerprint_text.cpp

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

File [src/brep/fingerprint_text.cpp](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/fingerprint_text.cpp) · 551 lines

Recent commits:

- 2026-12-11 · `1777200ea` · Phase 1 up to Gate 1: steps 1 to 7, shapes in Python, viewer sizes, five planned steps
- 2026-12-09 · `9511bdf3d` · The fingerprint covers freeform faces (viewer fixes, item 6)
- 2026-12-07 · `eefd9f548` · The fingerprint of a part: its field equation and a code

Opening comment:

```cpp
// Sign convention: NEGATIVE inside (union = min). Units: millimetres.
//
// The equation of a part as text, and back.
```

> [!abstract]- Full source (551 lines)
> ```cpp
> // Sign convention: NEGATIVE inside (union = min). Units: millimetres.
> //
> // The equation of a part as text, and back.
> #include "fingerprint_text.h"
>
> #include <algorithm>
> #include <charconv>
> #include <cmath>
> #include <system_error>
> #include <utility>
> #include <vector>
>
> #include "fieldgeom/brep/check.h"
>
> namespace fg::brep {
> namespace {
>
> constexpr double kDegrees = 57.295779513082320877;  // in one radian
>
> const char* const kMeaning =
>     "# The field of one part, in mm, in the part's own frame. d(p) < 0 inside, 0 on the surface.\n"
>     "#   d(p) = side(p) * the least of\n"
>     "#            |f(p)|   for every face F whose point nearest to p is inside its edges\n"
>     "#            |p - E|  for every edge E\n"
>     "#            |p - V|  for every corner V\n"
>     "#   side(p) = -1 when p is on the material's side of the nearest of them, and else +1\n"
>     "# f(p) of a face, with '-' in front of its kind for -f(p), a hole:\n"
>     "#   plane     n.p - d\n"
>     "#   cylinder  |(p - o) x z| - r\n"
>     "#   cone      (|(p - o) x z| - r) cos(angle) - ((p - o).z) sin(angle)\n"
>     "#   sphere    |p - o| - r\n"
>     "#   torus     sqrt((|(p - o) x z| - R)^2 + ((p - o).z)^2) - r\n"
>     "# A freeform face has no closed f(p): |f(p)| is the distance from p to its surface S, with "
>     "the\n"
>     "# sign of (p - S).n at the nearest point of S, n the normal of S there:\n"
>     "#   bspline     S(u, v) = sum N_i(u) M_j(v) w_ij P_ij / sum N_i(u) M_j(v) w_ij, N and M the\n"
>     "#               B-spline bases of the degrees and knots in u and in v, the points P_ij row "
>     "after\n"
>     "#               row (u from row to row, v within a row), every w_ij 1 when no weights are "
>     "given.\n"
>     "#               n = dS/du x dS/dv\n"
>     "#   revolution  its curve turned about the axis through o along z. n = (the way it turns,\n"
>     "#               counterclockwise round z) x (the way the curve runs)\n"
>     "#   extrusion   its curve moved along z. n = (the way the curve runs) x z\n"
>     "# The curve of a swept face: a line from o along x, a circle or an ellipse that starts on x, "
>     "or a\n"
>     "# spline with its points, weights and knots as above.\n"
>     "# An edge runs from its first corner to its second. Circles and ellipses run "
>     "counterclockwise\n"
>     "# round z. After ':' come the edges of a face, one loop after the other with '|' between. "
>     "The\n"
>     "# face is on their left. '-E' runs the other way.\n";
>
> std::string number(double v, double per_unit) {
>   v = std::round(v * per_unit) / per_unit;
>   char buffer[400];
>   const auto end =
>       std::to_chars(buffer, buffer + sizeof buffer, v == 0.0 ? 0.0 : v, std::chars_format::fixed)
>           .ptr;
>   return std::string(buffer, end);
> }
> std::string mm(double v) { return number(v, 1e6); }
> std::string fine(double v) { return number(v, 1e9); }
> std::string place(Vec3 p) { return "(" + mm(p.x) + ", " + mm(p.y) + ", " + mm(p.z) + ")"; }
> std::string way(Vec3 d) { return "(" + fine(d.x) + ", " + fine(d.y) + ", " + fine(d.z) + ")"; }
> // Knots, weights and parameters: they do not change when the part moves.
> std::string plain(const std::vector<double>& list) {
>   std::string t = "(";
>   for (const double v : list) t += (t.size() == 1 ? "" : ", ") + number(v, 1e12);
>   return t + ")";
> }
> std::string points_text(const std::vector<Vec3>& points) {
>   std::string t = "(";
>   for (std::size_t i = 0; i < points.size(); ++i) {
>     const Vec3& p = points[i];
>     t += (i == 0 ? "" : ", ") + mm(p.x) + ", " + mm(p.y) + ", " + mm(p.z);
>   }
>   return t + ")";
> }
> // After the degree (and an edge's parameters).
> std::string spline_numbers(const std::vector<double>& knots, const std::vector<double>& weights,
>                            const std::vector<Vec3>& points) {
>   return " knots=" + plain(knots) + (weights.empty() ? "" : " weights=" + plain(weights)) +
>          " points=" + points_text(points);
> }
>
> // The curve a surface of revolution or extrusion sweeps.
> std::string swept_text(const Model& m, const Curve& c) {
>   const std::string o = " o=" + place(c.frame.origin);
>   const std::string axes = o + " x=" + way(c.frame.x) + " z=" + way(c.frame.z);
>   switch (c.kind) {
>     case CurveKind::Line:
>       return "line" + o + " x=" + way(c.frame.x / norm(c.frame.x));
>     case CurveKind::Circle:
>       return "circle" + axes + " r=" + mm(c.params[0]);
>     case CurveKind::Ellipse:
>       return "ellipse" + axes + " a=" + mm(c.params[0]) + " b=" + mm(c.params[1]);
>     default:
>       break;
>   }
>   if (c.kind != CurveKind::BSpline || !has_data(m, c)) return "?";
>   const BSplineCurve& b = m.splines[c.spline];
>   return "spline degree=" + std::to_string(b.degree) + spline_numbers(b.knots, b.weights, b.points);
> }
>
> std::string edge_text(const Model& m, const Edge& e) {
>   const auto corner = [&](std::uint32_t v) {
>     return " V" + std::to_string(v < m.vertices.size() ? v + 1 : 0);
>   };
>   const std::string ends = corner(e.v0) + corner(e.v1);
>   if (e.curve >= m.curves.size() || !has_data(m, m.curves[e.curve])) return "?" + ends;
>   const Curve& c = m.curves[e.curve];
>   // The frame is turned over when the edge runs against its curve.
>   const std::string o = " o=" + place(c.frame.origin);
>   const std::string z = " z=" + way((e.same_sense ? 1.0 : -1.0) * c.frame.z);
>   const std::string axes = o + " x=" + way(c.frame.x) + z;
>   switch (c.kind) {
>     case CurveKind::Line:
>       return "line" + ends;
>     case CurveKind::Circle:
>       return "circle" + o + z + " r=" + mm(c.params[0]) + ends;
>     case CurveKind::Ellipse: {
>       // An ellipse is the same with x and with -x. One of the two is written, whichever the file
>       // chose: the one whose first coordinate that is not zero is positive (step #4).
>       Vec3 x = c.frame.x;
>       for (const double v : {x.x, x.y, x.z}) {
>         if (std::fabs(v) <= 1e-9) continue;
>         if (v < 0.0) x = -1.0 * x;
>         break;
>       }
>       return "ellipse" + o + " x=" + way(x) + z + " a=" + mm(c.params[0]) +
>              " b=" + mm(c.params[1]) + ends;
>     }
>     case CurveKind::Hyperbola:
>       return "hyperbola" + axes + " a=" + mm(c.params[0]) + " b=" + mm(c.params[1]) + ends;
>     case CurveKind::Parabola:
>       return "parabola" + axes + " f=" + mm(c.params[0]) + ends;
>     default:
>       break;
>   }
>   const BSplineCurve& b = m.splines[c.spline];
>   return "spline degree=" + std::to_string(b.degree) + " t=" + plain({e.t0, e.t1}) +
>          spline_numbers(b.knots, b.weights, b.points) + ends;
> }
>
> std::string surface_text(const Model& m, const Face& f) {
>   if (f.surface >= m.surfaces.size()) return "? no surface";
>   const Surface& s = m.surfaces[f.surface];
>   const double sense = f.same_sense ? 1.0 : -1.0;
>   const std::string sign = f.same_sense ? "+ " : "- ";
>   const std::string o = " o=" + place(s.frame.origin);
>   const std::string axis = o + " z=" + way(s.frame.z);
>   switch (s.kind) {
>     case SurfaceKind::Plane:
>       return "+ plane n=" + way(sense * s.frame.z) +
>              " d=" + mm(sense * dot(s.frame.origin, s.frame.z));
>     case SurfaceKind::Cylinder:
>       return sign + "cylinder" + axis + " r=" + mm(s.params[0]);
>     case SurfaceKind::Cone:
>       return sign + "cone" + axis + " r=" + mm(s.params[0]) +
>              " angle=" + fine(s.params[1] * kDegrees);
>     case SurfaceKind::Sphere:
>       return sign + "sphere" + o + " r=" + mm(s.params[0]);
>     case SurfaceKind::Torus:
>       return sign + "torus" + axis + " R=" + mm(s.params[0]) + " r=" + mm(s.params[1]);
>     default:
>       break;
>   }
>   if (!is_freeform(m, s)) return std::string("? ") + to_string(s.kind);
>   if (s.kind == SurfaceKind::Revolution) {
>     return sign + "revolution" + axis + " curve=" + swept_text(m, m.curves[s.curve]);
>   }
>   if (s.kind == SurfaceKind::Extrusion) {
>     return sign + "extrusion z=" + way(s.frame.z) + " curve=" + swept_text(m, m.curves[s.curve]);
>   }
>   const BSplineSurface& b = m.spline_surfaces[s.spline];
>   return sign + "bspline degrees=(" + std::to_string(b.degree_u) + ", " +
>          std::to_string(b.degree_v) + ") rows=" + std::to_string(b.rows) +
>          " knots_u=" + plain(b.knots_u) + " knots_v=" + plain(b.knots_v) +
>          (b.weights.empty() ? "" : " weights=" + plain(b.weights)) +
>          " points=" + points_text(b.points);
> }
>
> // One line of an equation, read from left to right. After the first thing that does not fit
> // nothing more is read.
> class Line {
>  public:
>   explicit Line(std::string_view text) : s_(text) {}
>   bool good() const { return good_; }
>   void fail() { good_ = false; }
>   bool done() {
>     skip();
>     return s_.empty();
>   }
>   bool take(std::string_view word) {
>     skip();
>     if (!s_.starts_with(word)) return false;
>     s_.remove_prefix(word.size());
>     return true;
>   }
>   void need(std::string_view word) { good_ = good_ && take(word); }
>   double number(std::string_view name) {
>     need(name);
>     double v = 0.0;
>     read(v);
>     good_ = good_ && std::isfinite(v) && std::fabs(v) < 1e12;
>     return good_ ? v : 0.0;
>   }
>   std::vector<double> list(std::string_view name) {
>     std::vector<double> out;
>     need(name);
>     need("(");
>     do {
>       out.push_back(number(""));
>     } while (good_ && take(","));
>     need(")");
>     return out;
>   }
>   Vec3 vector(std::string_view name) {
>     const std::vector<double> v = list(name);
>     good_ = good_ && v.size() == 3;
>     return good_ ? Vec3{v[0], v[1], v[2]} : Vec3{};
>   }
>   // A number from 1 to `count`, as an index.
>   std::uint32_t index(std::string_view letter, std::size_t count) {
>     need(letter);
>     std::uint32_t v = 0;
>     read(v);
>     good_ = good_ && v >= 1 && v <= count;
>     return good_ ? v - 1 : 0;
>   }
>   Frame3 frame(Vec3 origin, Vec3 z, Vec3 x) {
>     Frame3 f;
>     double skew = 0.0;
>     good_ = good_ && norm(z) > 0.5 && make_frame(origin, z, x, f, skew);
>     return f;
>   }
>   Frame3 frame(Vec3 origin, Vec3 z) {
>     good_ = good_ && norm(z) > 0.5;
>     return good_ ? frame(origin, z, any_perpendicular(z / norm(z))) : Frame3{};
>   }
>
>  private:
>   void skip() {
>     while (!s_.empty() && s_.front() == ' ') s_.remove_prefix(1);
>   }
>   template <class T>
>   void read(T& v) {
>     skip();
>     const auto r = std::from_chars(s_.data(), s_.data() + s_.size(), v);
>     good_ = good_ && r.ec == std::errc();
>     if (good_) s_.remove_prefix(static_cast<std::size_t>(r.ptr - s_.data()));
>   }
>   std::string_view s_;
>   bool good_ = true;
> };
>
> bool knots_ok(const std::vector<double>& k) {
>   return !k.empty() && std::is_sorted(k.begin(), k.end()) && k.front() < k.back();
> }
> bool weights_ok(const std::vector<double>& w, std::size_t n) {
>   return w.empty() ||
>          (w.size() == n && std::all_of(w.begin(), w.end(), [](double v) { return v > 0.0; }));
> }
>
> // The parameters `t` come only with an edge.
> void read_spline(Line& line, Model& m, Curve& c, Edge* e) {
>   BSplineCurve b;
>   const double degree = line.number("degree=");
>   const std::vector<double> t = e != nullptr ? line.list("t=") : std::vector<double>{0.0, 1.0};
>   b.knots = line.list("knots=");
>   if (line.take("weights=")) b.weights = line.list("");
>   const std::vector<double> p = line.list("points=");
>   const std::size_t n = p.size() / 3;
>   if (!line.good() || !(degree >= 1.0 && degree <= kMaxCurveDegree) ||
>       degree != std::floor(degree) || t.size() != 2 || t[0] == t[1] || p.size() % 3 != 0 ||
>       static_cast<double>(n) <= degree ||
>       b.knots.size() != n + static_cast<std::size_t>(degree) + 1 || !weights_ok(b.weights, n) ||
>       !knots_ok(b.knots)) {
>     return line.fail();
>   }
>   b.degree = static_cast<std::uint32_t>(degree);
>   for (std::size_t i = 0; i < n; ++i) b.points.push_back({p[3 * i], p[3 * i + 1], p[3 * i + 2]});
>   c.kind = CurveKind::BSpline;
>   c.spline = static_cast<std::uint32_t>(m.splines.size());
>   m.splines.push_back(std::move(b));
>   if (e != nullptr) {
>     e->t0 = t[0];
>     e->t1 = t[1];
>     e->same_sense = t[1] > t[0];
>   }
> }
>
> // A circle, an ellipse, a hyperbola or a parabola. The x of a circle comes only when `circle_x`.
> void read_conic(Line& line, Curve& c, bool circle_x) {
>   const bool circle = line.take("circle");
>   c.kind = circle                   ? CurveKind::Circle
>            : line.take("ellipse")   ? CurveKind::Ellipse
>            : line.take("hyperbola") ? CurveKind::Hyperbola
>            : line.take("parabola")  ? CurveKind::Parabola
>                                     : CurveKind::Unsupported;
>   if (c.kind == CurveKind::Unsupported) return line.fail();
>   const bool with_x = !circle || circle_x;
>   const Vec3 o = line.vector("o=");
>   const Vec3 x = with_x ? line.vector("x=") : Vec3{};
>   const Vec3 z = line.vector("z=");
>   c.frame = with_x ? line.frame(o, z, x) : line.frame(o, z);
>   const bool two = c.kind == CurveKind::Ellipse || c.kind == CurveKind::Hyperbola;
>   c.params[0] = line.number(circle ? "r=" : (two ? "a=" : "f="));
>   if (two) c.params[1] = line.number("b=");
>   if (!(c.params[0] > 0.0) || (two && !(c.params[1] > 0.0))) line.fail();
> }
>
> void read_bspline(Line& line, Model& m, Surface& s) {
>   BSplineSurface b;
>   const std::vector<double> degrees = line.list("degrees=");
>   const double rows = line.number("rows=");
>   b.knots_u = line.list("knots_u=");
>   b.knots_v = line.list("knots_v=");
>   if (line.take("weights=")) b.weights = line.list("");
>   const std::vector<double> p = line.list("points=");
>   const auto whole = [](double v, double most) {
>     return v >= 1.0 && v <= most && v == std::floor(v);
>   };
>   constexpr double kMost = kMaxSurfaceDegree;
>   if (!line.good() || degrees.size() != 2 || !whole(degrees[0], kMost) ||
>       !whole(degrees[1], kMost) || !whole(rows, 1e9) || p.size() % 3 != 0 ||
>       (p.size() / 3) % static_cast<std::size_t>(rows) != 0) {
>     return line.fail();
>   }
>   const std::size_t n = p.size() / 3;
>   b.degree_u = static_cast<std::uint32_t>(degrees[0]);
>   b.degree_v = static_cast<std::uint32_t>(degrees[1]);
>   b.rows = static_cast<std::uint32_t>(rows);
>   const std::size_t columns = n / b.rows;
>   if (b.rows <= b.degree_u || columns <= b.degree_v ||
>       b.knots_u.size() != b.rows + b.degree_u + 1 || b.knots_v.size() != columns + b.degree_v + 1 ||
>       !knots_ok(b.knots_u) || !knots_ok(b.knots_v) || !weights_ok(b.weights, n)) {
>     return line.fail();
>   }
>   for (std::size_t i = 0; i < n; ++i) b.points.push_back({p[3 * i], p[3 * i + 1], p[3 * i + 2]});
>   s.kind = SurfaceKind::BSpline;
>   s.spline = static_cast<std::uint32_t>(m.spline_surfaces.size());
>   m.spline_surfaces.push_back(std::move(b));
> }
>
> void read_swept(Line& line, Model& m, Surface& s, bool turned) {
>   s.kind = turned ? SurfaceKind::Revolution : SurfaceKind::Extrusion;
>   const Vec3 o = turned ? line.vector("o=") : Vec3{};
>   const Vec3 z = line.vector("z=");
>   s.frame = line.frame(o, z);
>   line.need("curve=");
>   Curve c;
>   if (line.take("line")) {
>     c.kind = CurveKind::Line;
>     const Vec3 from = line.vector("o=");
>     const Vec3 x = line.vector("x=");
>     if (!line.good() || !(norm(x) > 0.5)) return line.fail();
>     c.frame = line.frame(from, any_perpendicular(x / norm(x)), x / norm(x));
>   } else if (line.take("spline")) {
>     read_spline(line, m, c, nullptr);
>   } else {
>     read_conic(line, c, true);
>   }
>   if (!line.good()) return;
>   s.curve = static_cast<std::uint32_t>(m.curves.size());
>   m.curves.push_back(c);
> }
>
> void read_edge(Line& line, Model& m) {
>   Edge e;
>   Curve c;
>   const auto ends = [&] {
>     e.v0 = line.index("V", m.vertices.size());
>     e.v1 = line.index("V", m.vertices.size());
>   };
>   if (line.take("line")) {
>     c.kind = CurveKind::Line;
>     ends();
>     if (!line.good()) return;
>     const Vec3 from = m.vertices[e.v0].point;
>     const Vec3 along = m.vertices[e.v1].point - from;
>     e.t1 = norm(along);
>     if (!(e.t1 > 0.0)) return line.fail();
>     c.frame = line.frame(from, any_perpendicular(along / e.t1), along / e.t1);
>   } else if (line.take("spline")) {
>     read_spline(line, m, c, &e);
>     ends();
>   } else {
>     read_conic(line, c, false);
>     ends();
>     if (!line.good()) return;
>     e.t0 = parameter_of(c, m.vertices[e.v0].point);
>     e.t1 = e.v0 == e.v1 ? e.t0 : parameter_of(c, m.vertices[e.v1].point);
>     const bool turns = c.kind == CurveKind::Circle || c.kind == CurveKind::Ellipse;
>     if (turns && e.t1 <= e.t0) e.t1 += 360.0 / kDegrees;
>     if (!(e.t1 > e.t0)) return line.fail();
>   }
>   e.curve = static_cast<std::uint32_t>(m.curves.size());
>   m.curves.push_back(c);
>   m.edges.push_back(e);
> }
>
> void read_face(Line& line, Model& m) {
>   Face f;
>   Surface s;
>   f.same_sense = !line.take("-");
>   if (f.same_sense) line.need("+");
>   if (line.take("plane")) {
>     s.kind = SurfaceKind::Plane;
>     const Vec3 n = line.vector("n=");
>     const double d = line.number("d=");
>     s.frame = line.frame(d * n, n);
>   } else if (line.take("bspline")) {
>     read_bspline(line, m, s);
>   } else if (line.take("revolution")) {
>     read_swept(line, m, s, true);
>   } else if (line.take("extrusion")) {
>     read_swept(line, m, s, false);
>   } else if (line.take("sphere")) {
>     s.kind = SurfaceKind::Sphere;
>     s.frame.origin = line.vector("o=");
>     s.params[0] = line.number("r=");
>     if (!(s.params[0] > 0.0)) line.fail();
>   } else {
>     s.kind = line.take("cylinder") ? SurfaceKind::Cylinder
>              : line.take("cone")   ? SurfaceKind::Cone
>              : line.take("torus")  ? SurfaceKind::Torus
>                                    : SurfaceKind::Unsupported;
>     if (s.kind == SurfaceKind::Unsupported) return line.fail();
>     const Vec3 o = line.vector("o=");
>     const Vec3 z = line.vector("z=");
>     s.frame = line.frame(o, z);
>     s.params[0] = line.number(s.kind == SurfaceKind::Torus ? "R=" : "r=");
>     if (s.kind == SurfaceKind::Torus) {
>       s.params[1] = line.number("r=");
>       if (!(s.params[1] > 0.0 && s.params[1] < s.params[0])) line.fail();
>     } else if (s.kind == SurfaceKind::Cone) {
>       s.params[1] = line.number("angle=") / kDegrees;
>       if (!(s.params[0] >= 0.0 && s.params[1] > 0.0 && s.params[1] < 90.0 / kDegrees)) line.fail();
>     } else if (!(s.params[0] > 0.0)) {
>       line.fail();
>     }
>   }
>   line.need(":");
>   while (line.good() && !line.done()) {
>     Loop l;
>     while (line.good() && !line.done() && !line.take("|")) {
>       if (line.take("V")) {
>         l.vertex = line.index("", m.vertices.size());
>       } else {
>         const bool reversed = line.take("-");
>         l.coedges.push_back({line.index("E", m.edges.size()), reversed});
>       }
>     }
>     if (l.coedges.empty() == (l.vertex == kNoIndex)) line.fail();  // one of the two
>     f.loops.push_back(std::move(l));
>   }
>   f.surface = static_cast<std::uint32_t>(m.surfaces.size());
>   m.surfaces.push_back(s);
>   m.faces.push_back(std::move(f));
> }
>
> }  // namespace
>
> std::string equation_text(const Model& m, const Fingerprint& print) {
>   std::string t = "fieldgeom fingerprint 1\ncode " + print.code + "\nstatus " +
>                   (print.complete ? "complete" : "INCOMPLETE: " + print.missing) + "\n" + kMeaning;
>   for (std::size_t i = 0; i < m.vertices.size(); ++i) {
>     t += "V" + std::to_string(i + 1) + " = " + place(m.vertices[i].point) + "\n";
>   }
>   for (std::size_t i = 0; i < m.edges.size(); ++i) {
>     t += "E" + std::to_string(i + 1) + " = " + edge_text(m, m.edges[i]) + "\n";
>   }
>   for (std::size_t i = 0; i < m.faces.size(); ++i) {
>     t += "F" + std::to_string(i + 1) + " = " + surface_text(m, m.faces[i]) + " :";
>     bool first = true;
>     for (const Loop& l : m.faces[i].loops) {
>       t += first ? "" : " |";
>       first = false;
>       for (const CoEdge& c : l.coedges) {
>         t += (c.reversed ? " -E" : " E") + std::to_string(c.edge < m.edges.size() ? c.edge + 1 : 0);
>       }
>       if (l.coedges.empty()) {
>         t += " V" + std::to_string(l.vertex < m.vertices.size() ? l.vertex + 1 : 0);
>       }
>     }
>     t += "\n";
>   }
>   for (const Shell& s : m.solids[0].shells) {
>     t += s.is_void ? "cavity =" : "shell =";
>     for (const std::uint32_t f : s.faces) t += " F" + std::to_string(f + 1);
>     t += "\n";
>   }
>   return t;
> }
>
> bool read_equation(std::string_view text, Model& out, std::string& why) {
>   out = {};
>   why.clear();
>   out.solids.emplace_back();
>   std::size_t row = 0;
>   while (!text.empty()) {
>     const std::size_t end = std::min(text.find('\n'), text.size());
>     std::string_view s = text.substr(0, end);
>     text.remove_prefix(std::min(end + 1, text.size()));
>     if (s.ends_with('\r')) s.remove_suffix(1);
>     ++row;
>     const auto refuse = [&](const std::string& what) {
>       why = "line " + std::to_string(row) + ": " + what;
>       return false;
>     };
>     if (row == 1) {
>       if (s != "fieldgeom fingerprint 1") return refuse("not a fingerprint of version 1");
>       continue;
>     }
>     if (s.starts_with("status ")) {
>       if (s != "status complete") return refuse("the equation is not complete");
>       continue;
>     }
>     if (s.empty() || s.starts_with("#") || s.starts_with("code ")) continue;
>     Line line(s);
>     if (line.take("V")) {
>       line.need(std::to_string(out.vertices.size() + 1) + " =");
>       out.vertices.push_back({line.vector(""), {}});
>     } else if (line.take("E")) {
>       line.need(std::to_string(out.edges.size() + 1) + " =");
>       read_edge(line, out);
>     } else if (line.take("F")) {
>       line.need(std::to_string(out.faces.size() + 1) + " =");
>       read_face(line, out);
>     } else {
>       Shell shell;
>       shell.is_void = line.take("cavity");
>       if (!shell.is_void) line.need("shell");
>       line.need("=");
>       while (line.good() && !line.done()) {
>         shell.faces.push_back(line.index("F", out.faces.size()));
>       }
>       out.solids[0].shells.push_back(std::move(shell));
>     }
>     if (!line.good() || !line.done()) return refuse("cannot be read");
>   }
>   if (out.solids[0].shells.empty()) {
>     why = "the text holds no shell";
>     return false;
>   }
>   return true;
> }
>
> }  // namespace fg::brep
> ```
<!-- context:end -->

## Connections
- [[Line]] - `contains` [EXTRACTED]
- [[algorithm]] - `imports` [EXTRACTED]
- [[charconv]] - `imports` [EXTRACTED]
- [[check_7]] - `imports` [EXTRACTED]
- [[cmath]] - `imports` [EXTRACTED]
- [[edge_text()]] - `contains` [EXTRACTED]
- [[equation_text()]] - `contains` [EXTRACTED]
- [[fine()]] - `contains` [EXTRACTED]
- [[fingerprint_text.h]] - `imports` [EXTRACTED]
- [[knots_ok()]] - `contains` [EXTRACTED]
- [[mm()]] - `contains` [EXTRACTED]
- [[number()_6]] - `contains` [EXTRACTED]
- [[place()_3]] - `contains` [EXTRACTED]
- [[plain()_1]] - `contains` [EXTRACTED]
- [[points_text()]] - `contains` [EXTRACTED]
- [[read_bspline()]] - `contains` [EXTRACTED]
- [[read_conic()]] - `contains` [EXTRACTED]
- [[read_edge()]] - `contains` [EXTRACTED]
- [[read_equation()]] - `contains` [EXTRACTED]
- [[read_face()]] - `contains` [EXTRACTED]
- [[read_spline()]] - `contains` [EXTRACTED]
- [[read_swept()]] - `contains` [EXTRACTED]
- [[spline_numbers()]] - `contains` [EXTRACTED]
- [[surface_text()]] - `contains` [EXTRACTED]
- [[swept_text()]] - `contains` [EXTRACTED]
- [[system_error]] - `imports` [EXTRACTED]
- [[utility]] - `imports` [EXTRACTED]
- [[vector_167]] - `imports` [EXTRACTED]
- [[way()]] - `contains` [EXTRACTED]
- [[weights_ok()]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_243
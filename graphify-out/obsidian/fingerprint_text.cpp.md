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

File [src/brep/fingerprint_text.cpp](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/fingerprint_text.cpp) · 408 lines

Recent commits:

- 2026-12-07 · `eefd9f548` · The fingerprint of a part: its field equation and a code

Opening comment:

```cpp
// Sign convention: NEGATIVE inside (union = min). Units: millimetres.
//
// The equation of a part as text, and back.
```

> [!abstract]- Full source (408 lines)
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
>     case CurveKind::Ellipse:
>       return "ellipse" + axes + " a=" + mm(c.params[0]) + " b=" + mm(c.params[1]) + ends;
>     case CurveKind::Hyperbola:
>       return "hyperbola" + axes + " a=" + mm(c.params[0]) + " b=" + mm(c.params[1]) + ends;
>     case CurveKind::Parabola:
>       return "parabola" + axes + " f=" + mm(c.params[0]) + ends;
>     default:
>       break;
>   }
>   const BSplineCurve& b = m.splines[c.spline];
>   std::string t = "spline degree=" + std::to_string(b.degree) + " t=" + plain({e.t0, e.t1}) +
>                   " knots=" + plain(b.knots) +
>                   (b.weights.empty() ? "" : " weights=" + plain(b.weights)) + " points=(";
>   for (std::size_t i = 0; i < b.points.size(); ++i) {
>     const Vec3& p = b.points[i];
>     t += (i == 0 ? "" : ", ") + mm(p.x) + ", " + mm(p.y) + ", " + mm(p.z);
>   }
>   return t + ")" + ends;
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
>       return std::string("? ") + to_string(s.kind);
>   }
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
> void read_spline(Line& line, Model& m, Curve& c, Edge& e) {
>   BSplineCurve b;
>   const double degree = line.number("degree=");
>   const std::vector<double> t = line.list("t=");
>   b.knots = line.list("knots=");
>   if (line.take("weights=")) b.weights = line.list("");
>   const std::vector<double> p = line.list("points=");
>   const std::size_t n = p.size() / 3;
>   if (!line.good() || !(degree >= 1.0 && degree <= kMaxCurveDegree) ||
>       degree != std::floor(degree) || t.size() != 2 || t[0] == t[1] || p.size() % 3 != 0 ||
>       static_cast<double>(n) <= degree ||
>       b.knots.size() != n + static_cast<std::size_t>(degree) + 1 ||
>       (!b.weights.empty() && b.weights.size() != n) ||
>       !std::is_sorted(b.knots.begin(), b.knots.end()) || !(b.knots.front() < b.knots.back()) ||
>       std::any_of(b.weights.begin(), b.weights.end(), [](double w) { return !(w > 0.0); })) {
>     return line.fail();
>   }
>   b.degree = static_cast<std::uint32_t>(degree);
>   for (std::size_t i = 0; i < n; ++i) b.points.push_back({p[3 * i], p[3 * i + 1], p[3 * i + 2]});
>   c.kind = CurveKind::BSpline;
>   c.spline = static_cast<std::uint32_t>(m.splines.size());
>   m.splines.push_back(std::move(b));
>   e.t0 = t[0];
>   e.t1 = t[1];
>   e.same_sense = t[1] > t[0];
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
>     read_spline(line, m, c, e);
>     ends();
>   } else {
>     const bool circle = line.take("circle");
>     c.kind = circle                   ? CurveKind::Circle
>              : line.take("ellipse")   ? CurveKind::Ellipse
>              : line.take("hyperbola") ? CurveKind::Hyperbola
>              : line.take("parabola")  ? CurveKind::Parabola
>                                       : CurveKind::Unsupported;
>     if (c.kind == CurveKind::Unsupported) return line.fail();
>     const Vec3 o = line.vector("o=");
>     const Vec3 x = circle ? Vec3{} : line.vector("x=");
>     const Vec3 z = line.vector("z=");
>     c.frame = circle ? line.frame(o, z) : line.frame(o, z, x);
>     const bool two = c.kind == CurveKind::Ellipse || c.kind == CurveKind::Hyperbola;
>     c.params[0] = line.number(circle ? "r=" : (two ? "a=" : "f="));
>     if (two) c.params[1] = line.number("b=");
>     ends();
>     if (!line.good() || !(c.params[0] > 0.0) || (two && !(c.params[1] > 0.0))) return line.fail();
>     e.t0 = parameter_of(c, m.vertices[e.v0].point);
>     e.t1 = e.v0 == e.v1 ? e.t0 : parameter_of(c, m.vertices[e.v1].point);
>     const bool turns = circle || c.kind == CurveKind::Ellipse;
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
- [[brepcheck.h]] - `imports` [EXTRACTED]
- [[charconv]] - `imports` [EXTRACTED]
- [[cmath]] - `imports` [EXTRACTED]
- [[edge_text()]] - `contains` [EXTRACTED]
- [[equation_text()]] - `contains` [EXTRACTED]
- [[fine()]] - `contains` [EXTRACTED]
- [[fingerprint_text.h]] - `imports` [EXTRACTED]
- [[mm()]] - `contains` [EXTRACTED]
- [[number()_5]] - `contains` [EXTRACTED]
- [[place()_1]] - `contains` [EXTRACTED]
- [[plain()_1]] - `contains` [EXTRACTED]
- [[read_edge()]] - `contains` [EXTRACTED]
- [[read_equation()]] - `contains` [EXTRACTED]
- [[read_face()]] - `contains` [EXTRACTED]
- [[read_spline()]] - `contains` [EXTRACTED]
- [[surface_text()]] - `contains` [EXTRACTED]
- [[system_error]] - `imports` [EXTRACTED]
- [[utility]] - `imports` [EXTRACTED]
- [[vector_122]] - `imports` [EXTRACTED]
- [[way()]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_243
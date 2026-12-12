---
source_file: "tests/reader_test.cpp"
type: "code"
community: "Community 213"
location: "L1"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_213
---

# reader_test.cpp

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

File [tests/reader_test.cpp](vscode://file/C:/Users/3agamawy/fieldgeom/tests/reader_test.cpp) · 766 lines

Recent commits:

- 2026-12-08 · `596a825f1` · Freeform faces: B-spline surfaces and surfaces of revolution and extrusion get exact-bound distances
- 2026-12-06 · `961259f50` · brep: a small torus face with such edges finds its starting points
- 2026-12-06 · `4be2b1e89` · step, brep: read hyperbolas and parabolas, read B-spline edge curves as known geometry
- 2026-12-05 · `83f8c787e` · step reader: a B-spline surface keeps the box of its control points
- 2026-12-03 · `936aa5bdc` · P1: exact boxes along arcs, saved views are not placements, census kinds
- 2026-12-03 · `120dcd902` · P1: reader test against the generated STEP files

Opening comment:

```cpp
// Sign convention: NEGATIVE inside (union = min). Units: millimetres.
//
// The STEP reader against the generated test files (tests/data/step, written by
// tools/gen_step_fixtures.py independently of the reader). P1 pass criteria 3 to 8.
//
// Groups of files. "valid", "units", "assembly": sound models, compared in full. "tolerance": a
// vertex was moved by a known amount. "unsupported": sound models with content the reader does
// not convert. "damaged": models with a planted defect, where the file may hold instances the
// reader rightly never reaches, so only what the reader returns is compared.
```

> [!abstract]- Full source (766 lines)
> ```cpp
> // Sign convention: NEGATIVE inside (union = min). Units: millimetres.
> //
> // The STEP reader against the generated test files (tests/data/step, written by
> // tools/gen_step_fixtures.py independently of the reader). P1 pass criteria 3 to 8.
> //
> // Groups of files. "valid", "units", "assembly": sound models, compared in full. "tolerance": a
> // vertex was moved by a known amount. "unsupported": sound models with content the reader does
> // not convert. "damaged": models with a planted defect, where the file may hold instances the
> // reader rightly never reaches, so only what the reader returns is compared.
> #include <algorithm>
> #include <array>
> #include <cctype>
> #include <cmath>
> #include <cstdint>
> #include <fstream>
> #include <map>
> #include <set>
> #include <sstream>
> #include <string>
> #include <vector>
>
> #include <gtest/gtest.h>
>
> #include "fieldgeom/brep/model.h"
> #include "fieldgeom/brep/tessellate.h"
> #include "fieldgeom/core/job.h"
> #include "fieldgeom/io/importer.h"
> #include "fieldgeom/io/source.h"
> #include "fieldgeom/step/reader.h"
>
> namespace {
>
> // ---------------------------------------------------------------- the expected data
> struct XV3 {
>   double x, y, z;
> };
> struct XVertex {
>   std::uint64_t id;
>   XV3 p;
> };
> struct XGeo {
>   std::uint64_t id;
>   const char* kind;
>   XV3 o, x, y, z;
>   std::array<double, 2> params;
> };
> struct XEdge {
>   std::uint64_t id, curve, v0, v1;
>   double t0, t1;
>   bool same;
> };
> struct XCoEdge {
>   std::uint64_t edge;
>   bool reversed;
> };
> struct XLoop {
>   std::uint64_t vertex;
>   std::vector<XCoEdge> coedges;
> };
> struct XFace {
>   std::uint64_t id, surface;
>   bool same;
>   std::vector<XLoop> loops;
> };
> struct XShell {
>   std::uint64_t id;
>   bool is_void, closed;
>   int genus;
>   std::uint32_t v, e, f, l, open_loops, boundary, nonmanifold, misoriented;
>   std::vector<std::uint64_t> faces;
> };
> struct XSolid {
>   std::uint64_t id;
>   const char* name;
>   // The box of its vertices and edges, from a fine sampling of the curves the file was written
>   // from. Not given when a curve is written as something the generator does not know.
>   bool has_box;
>   XV3 box_min, box_max;
>   std::vector<XShell> shells;
> };
> struct XPart {
>   const char* name;
>   double length, angle, stated, measured;
>   std::vector<XVertex> vertices;
>   std::vector<XGeo> curves, surfaces;
>   std::vector<XEdge> edges;
>   std::vector<XFace> faces;
>   std::vector<XSolid> solids;
> };
> struct XOcc {
>   const char* path;
>   const char* part;
>   std::array<double, 12> frame;  // origin, x, y, z
> };
> struct XDiag {
>   const char* code;
>   std::uint64_t id;    // 0: any instance
>   std::uint32_t line;  // 0: any line
>   std::uint32_t n;
> };
> struct XFile {
>   const char* name;
>   const char* group;
>   bool exact_codes;
>   std::uint64_t instances;  // 0: the text itself is damaged, so the count is not fixed
>   std::vector<XPart> parts;
>   std::vector<XOcc> occurrences;
>   std::vector<XDiag> diags;
> };
>
> // Each file of the table is a variable of its own, set up by a function of its own that is not
> // optimized. As one initializer, and later as one function, the table ran MSVC out of heap space
> // (C1060).
> std::vector<XFile>& all_files() {
>   static std::vector<XFile> all;
>   return all;
> }
> bool add_file(XFile file) {
>   all_files().push_back(std::move(file));
>   return true;
> }
> #ifdef _MSC_VER
> #pragma optimize("", off)
> #endif
> #define FG_JOIN_NAMES(a, b) a##b
> #define FG_JOIN(a, b) FG_JOIN_NAMES(a, b)
> #define FG_EXPECTED_FILE(...) \
>   [[maybe_unused]] const bool FG_JOIN(kExpected, __COUNTER__) = add_file(XFile __VA_ARGS__);
> #include "step/expected_models.inc"
> #undef FG_EXPECTED_FILE
> #undef FG_JOIN
> #undef FG_JOIN_NAMES
> #ifdef _MSC_VER
> #pragma optimize("", on)
> #endif
> const std::vector<XFile>& expected_files() { return all_files(); }
>
> // ---------------------------------------------------------------- helpers
> std::string read_file(const std::string& name) {
>   std::ifstream in(std::string(FG_TEST_DATA_DIR) + "/step/" + name, std::ios::binary);
>   std::ostringstream s;
>   s << in.rdbuf();
>   return s.str();
> }
>
> fg::io::ImportResult import(const std::string& name) {
>   return fg::step::read(read_file(name), name, fg::null_job_context());
> }
>
> // Criterion 3: within one unit in the last place. `scale` is the size of the quantity the
> // number belongs to (the largest component of its vector), so that a component that is zero in
> // exact arithmetic may carry the rounding of the others.
> bool within_ulp(double got, double want, double scale) {
>   const double m = std::max({std::fabs(want), std::fabs(scale), 1e-300});
>   return std::fabs(got - want) <= std::nextafter(m, INFINITY) - m;
> }
> double scale_of(const XV3& v) { return std::max({std::fabs(v.x), std::fabs(v.y), std::fabs(v.z)}); }
> bool is_zero(const XV3& v) { return v.x == 0.0 && v.y == 0.0 && v.z == 0.0; }
>
> void expect_vec(const fg::Vec3& got, const XV3& want, const std::string& what) {
>   const double s = scale_of(want);
>   EXPECT_TRUE(within_ulp(got.x, want.x, s) && within_ulp(got.y, want.y, s) &&
>               within_ulp(got.z, want.z, s))
>       << what << ": got (" << got.x << ", " << got.y << ", " << got.z << "), want (" << want.x
>       << ", " << want.y << ", " << want.z << ")";
> }
>
> template <class T>
> std::map<std::uint64_t, std::uint32_t> by_entity(const std::vector<T>& items) {
>   std::map<std::uint64_t, std::uint32_t> m;
>   for (std::uint32_t i = 0; i < items.size(); ++i) m[items[i].source.entity_id] = i;
>   return m;
> }
>
> // The kinds whose placement and numbers the reader holds.
> bool has_frame(fg::brep::SurfaceKind k) { return fg::brep::is_exact(k); }
> bool has_frame(fg::brep::CurveKind k) { return fg::brep::is_conic(k); }
>
> // `lenient`: an expected item the reader never reached is not a fault (damaged files).
> template <class Item>
> void expect_geometry(const std::vector<Item>& items, const std::vector<XGeo>& want,
>                      const char* what, bool lenient) {
>   const auto index = by_entity(items);
>   for (const XGeo& x : want) {
>     const std::string tag = std::string(what) + " #" + std::to_string(x.id);
>     auto it = index.find(x.id);
>     if (it == index.end()) {
>       if (!lenient) ADD_FAILURE() << tag << " is missing";
>       continue;
>     }
>     const Item& g = items[it->second];
>     EXPECT_STREQ(fg::brep::to_string(g.kind), x.kind) << tag;
>     if (!has_frame(g.kind)) continue;
>     expect_vec(g.frame.origin, x.o, tag + " origin");
>     if (!is_zero(x.x)) expect_vec(g.frame.x, x.x, tag + " x");
>     if (!is_zero(x.y)) expect_vec(g.frame.y, x.y, tag + " y");
>     if (!is_zero(x.z)) expect_vec(g.frame.z, x.z, tag + " z");
>     for (std::size_t k = 0; k < 2; ++k) {
>       EXPECT_TRUE(within_ulp(g.params[k], x.params[k], 0.0))
>           << tag << " parameter " << k << ": got " << g.params[k] << ", want " << x.params[k];
>     }
>   }
> }
>
> // A loop may start at any of its edges: the same cycle, compared up to rotation.
> bool same_cycle(const fg::brep::Model& m, const fg::brep::Loop& loop, const XLoop& want) {
>   const std::size_t n = want.coedges.size();
>   if (loop.coedges.size() != n) return false;
>   if (n == 0) return true;
>   for (std::size_t shift = 0; shift < n; ++shift) {
>     bool same = true;
>     for (std::size_t c = 0; c < n && same; ++c) {
>       const fg::brep::CoEdge& ce = loop.coedges[(c + shift) % n];
>       same = ce.edge < m.edges.size() &&
>              m.edges[ce.edge].source.entity_id == want.coedges[c].edge &&
>              ce.reversed == want.coedges[c].reversed;
>     }
>     if (same) return true;
>   }
>   return false;
> }
>
> void expect_part(const fg::io::Part& part, const XPart& x, const std::string& group) {
>   const fg::brep::Model& m = part.model;
>   const bool lenient = group == "damaged";
>   SCOPED_TRACE(std::string("part \"") + x.name + "\"");
>   EXPECT_EQ(part.units.length_to_mm, x.length);
>   EXPECT_EQ(part.units.angle_to_rad, x.angle);
>   EXPECT_TRUE(within_ulp(part.stated_tolerance, x.stated, 0.0))
>       << part.stated_tolerance << " vs " << x.stated;
>   if (x.measured >= 0.0) {
>     // Criterion 8: the constructed displacement, within rounding.
>     EXPECT_NEAR(part.check.measured_tolerance, x.measured, 1e-9 * std::max(1.0, x.measured));
>   } else if (group == "valid" || group == "units" || group == "assembly") {
>     EXPECT_LE(part.check.measured_tolerance, 1e-9);
>   }
>
>   // Criterion 3: counts and values. Every entity the generator wrote is there, nothing else.
>   if (!lenient) {
>     EXPECT_EQ(m.vertices.size(), x.vertices.size());
>     // The curves that surfaces sweep are kept with those of the edges.
>     const auto swept = std::count_if(m.surfaces.begin(), m.surfaces.end(),
>                                      [](const auto& s) { return s.curve != fg::brep::kNoIndex; });
>     EXPECT_EQ(m.curves.size(), x.curves.size() + static_cast<std::size_t>(swept));
>     EXPECT_EQ(m.surfaces.size(), x.surfaces.size());
>     EXPECT_EQ(m.edges.size(), x.edges.size());
>     EXPECT_EQ(m.faces.size(), x.faces.size());
>   }
>   EXPECT_EQ(m.solids.size(), x.solids.size());
>
>   const auto vindex = by_entity(m.vertices);
>   for (const XVertex& v : x.vertices) {
>     auto it = vindex.find(v.id);
>     if (it == vindex.end()) {
>       if (!lenient) ADD_FAILURE() << "vertex #" << v.id << " is missing";
>       continue;
>     }
>     expect_vec(m.vertices[it->second].point, v.p, "vertex #" + std::to_string(v.id));
>   }
>   expect_geometry(m.curves, x.curves, "curve", lenient);
>   expect_geometry(m.surfaces, x.surfaces, "surface", lenient);
>
>   auto id_of_vertex = [&](std::uint32_t i) -> std::uint64_t {
>     return i < m.vertices.size() ? m.vertices[i].source.entity_id : 0;
>   };
>   const auto eindex = by_entity(m.edges);
>   for (const XEdge& xe : x.edges) {
>     const std::string tag = "edge #" + std::to_string(xe.id);
>     auto it = eindex.find(xe.id);
>     if (it == eindex.end()) {
>       if (!lenient) ADD_FAILURE() << tag << " is missing";
>       continue;
>     }
>     const fg::brep::Edge& e = m.edges[it->second];
>     ASSERT_LT(e.curve, m.curves.size()) << tag;
>     EXPECT_EQ(m.curves[e.curve].source.entity_id, xe.curve) << tag;
>     EXPECT_EQ(id_of_vertex(e.v0), xe.v0) << tag;
>     EXPECT_EQ(id_of_vertex(e.v1), xe.v1) << tag;
>     EXPECT_EQ(e.same_sense, xe.same) << tag;
>     // The range is computed, not stated: it agrees to rounding of a few operations. On a
>     // B-spline curve it is found by a search, to about 1e-9 of the curve's range.
>     const bool searched = m.curves[e.curve].kind == fg::brep::CurveKind::BSpline;
>     const double tol =
>         (searched ? 1e-7 : 1e-12) * std::max({1.0, std::fabs(xe.t0), std::fabs(xe.t1)});
>     EXPECT_NEAR(e.t0, xe.t0, tol) << tag;
>     EXPECT_NEAR(e.t1, xe.t1, tol) << tag;
>   }
>
>   const auto findex = by_entity(m.faces);
>   for (const XFace& xf : x.faces) {
>     const std::string tag = "face #" + std::to_string(xf.id);
>     auto it = findex.find(xf.id);
>     if (it == findex.end()) {
>       if (!lenient) ADD_FAILURE() << tag << " is missing";
>       continue;
>     }
>     const fg::brep::Face& f = m.faces[it->second];
>     ASSERT_LT(f.surface, m.surfaces.size()) << tag;
>     const std::uint64_t surface_id = m.surfaces[f.surface].source.entity_id;
>     // A face whose surface could not be read keeps a stand-in without an id.
>     if (!(lenient && surface_id == 0)) EXPECT_EQ(surface_id, xf.surface) << tag;
>     EXPECT_EQ(f.same_sense, xf.same) << tag;
>     ASSERT_EQ(f.loops.size(), xf.loops.size()) << tag;
>     for (std::size_t l = 0; l < f.loops.size(); ++l) {
>       const auto& loop = f.loops[l];
>       const auto& xl = xf.loops[l];
>       if (xl.coedges.empty()) EXPECT_EQ(id_of_vertex(loop.vertex), xl.vertex) << tag;
>       EXPECT_TRUE(same_cycle(m, loop, xl)) << tag << " loop " << l << " is not the expected cycle";
>     }
>   }
>
>   // Criterion 5: topology of every shell.
>   const auto sindex = by_entity(m.solids);
>   for (const XSolid& xs : x.solids) {
>     const std::string tag = "solid #" + std::to_string(xs.id);
>     auto it = sindex.find(xs.id);
>     if (it == sindex.end()) {
>       ADD_FAILURE() << tag << " is missing";
>       continue;
>     }
>     const fg::brep::Solid& s = m.solids[it->second];
>     EXPECT_EQ(s.name, xs.name) << tag;
>     // How far the solid reaches: the engine's box, exact along lines, circles and ellipses,
>     // against the generator's own fine sampling of the curves, which falls short of the true
>     // box by less than 3e-7 of the largest radius.
>     if (xs.has_box && !lenient) {
>       const fg::brep::Extent box = fg::brep::extent_of(m, s, 1e-4);
>       EXPECT_TRUE(box.valid) << tag;
>       EXPECT_EQ(box.edges_not_measured, 0u) << tag;
>       const double got[6] = {box.min.x, box.min.y, box.min.z, box.max.x, box.max.y, box.max.z};
>       const double want[6] = {xs.box_min.x, xs.box_min.y, xs.box_min.z,
>                               xs.box_max.x, xs.box_max.y, xs.box_max.z};
>       for (int k = 0; k < 6; ++k) {
>         const double outwards = k < 3 ? want[k] - got[k] : got[k] - want[k];
>         EXPECT_GE(outwards, -1e-11) << tag << ", box value " << k;
>         EXPECT_LE(outwards, 1e-4) << tag << ", box value " << k;
>       }
>     }
>     ASSERT_EQ(s.shells.size(), xs.shells.size()) << tag;
>     ASSERT_LT(it->second, part.check.solids.size()) << tag;
>     const auto& sc = part.check.solids[it->second];
>     ASSERT_EQ(sc.shells.size(), s.shells.size()) << tag;
>     for (std::size_t k = 0; k < s.shells.size(); ++k) {
>       const auto& sh = s.shells[k];
>       const auto& c = sc.shells[k];
>       const XShell& xh = xs.shells[k];
>       const std::string st = tag + " shell #" + std::to_string(xh.id);
>       EXPECT_EQ(sh.source.entity_id, xh.id) << st;
>       EXPECT_EQ(sh.is_void, xh.is_void) << st;
>       EXPECT_EQ(sh.closed, xh.closed) << st;
>       EXPECT_EQ(c.closed, xh.closed) << st;
>       EXPECT_EQ(c.genus, xh.genus) << st;
>       EXPECT_EQ(c.vertices, xh.v) << st;
>       EXPECT_EQ(c.edges, xh.e) << st;
>       EXPECT_EQ(c.faces, xh.f) << st;
>       EXPECT_EQ(c.loops, xh.l) << st;
>       EXPECT_EQ(c.open_loops, xh.open_loops) << st;
>       EXPECT_EQ(c.boundary_edges, xh.boundary) << st;
>       EXPECT_EQ(c.nonmanifold_edges, xh.nonmanifold) << st;
>       EXPECT_EQ(c.misoriented_edges, xh.misoriented) << st;
>       std::vector<std::uint64_t> faces;
>       for (std::uint32_t fi : sh.faces) {
>         faces.push_back(fi < m.faces.size() ? m.faces[fi].source.entity_id : 0);
>       }
>       EXPECT_EQ(faces, xh.faces) << st;
>     }
>   }
> }
>
> // Criterion 6: the occurrence tree and every transform.
> void expect_assembly(const fg::io::ImportResult& r, const XFile& x) {
>   std::map<std::string, const XOcc*> want;
>   for (const XOcc& o : x.occurrences) want[o.path] = &o;
>   std::set<std::string> seen;
>   std::string root_name;
>   fg::io::visit(r.assembly, 1000, [&](const fg::io::Placed& p) {
>     if (p.path.empty()) root_name = r.assembly.components[p.component].name;
>     std::string path = root_name;
>     for (const auto* o : p.path) path += "/" + o->name;
>     EXPECT_TRUE(seen.insert(path).second) << "occurrence " << path << " appears twice";
>     auto it = want.find(path);
>     if (it == want.end()) {
>       ADD_FAILURE() << "unexpected occurrence " << path;
>       return;
>     }
>     const fg::io::Component& c = r.assembly.components[p.component];
>     const std::string part = c.part >= 0 ? r.parts[static_cast<std::size_t>(c.part)].name : "";
>     EXPECT_EQ(part, it->second->part) << path;
>     const auto& f = it->second->frame;
>     const fg::Vec3 got[4] = {p.to_root.origin, p.to_root.x, p.to_root.y, p.to_root.z};
>     for (std::size_t k = 0; k < 4; ++k) {
>       const double tol = (k == 0 ? 100.0 : 1.0) * 1e-12;
>       EXPECT_NEAR(got[k].x, f[3 * k], tol) << path << " vector " << k;
>       EXPECT_NEAR(got[k].y, f[3 * k + 1], tol) << path << " vector " << k;
>       EXPECT_NEAR(got[k].z, f[3 * k + 2], tol) << path << " vector " << k;
>     }
>   });
>   for (const auto& [path, o] : want) EXPECT_TRUE(seen.count(path)) << "missing occurrence " << path;
> }
>
> // What was reported. Each expected entry names a code and how often it must occur: at one
> // instance and line when those are given, in the whole file otherwise. With `exact_codes`,
> // nothing else may be reported as a warning or an error.
> void expect_diagnostics(const fg::io::ImportResult& r, const XFile& x) {
>   std::map<std::string, std::uint64_t> totals;
>   for (const XDiag& d : x.diags) {
>     totals[d.code] += d.n;
>     if (d.id == 0 && d.line == 0) continue;
>     std::uint32_t n = 0;
>     for (const auto& got : r.diagnostics.items()) {
>       if (got.code == d.code && (d.id == 0 || got.entity_id == d.id) &&
>           (d.line == 0 || got.line == d.line)) {
>         ++n;
>       }
>     }
>     EXPECT_EQ(n, d.n) << d.code << " at #" << d.id << ", line " << d.line;
>   }
>   for (const auto& [code, n] : totals) EXPECT_EQ(r.diagnostics.count(code), n) << code;
>   if (x.diags.empty()) EXPECT_EQ(r.accounting.reported, 0u);
>   if (!x.exact_codes) return;
>   for (const auto& got : r.diagnostics.items()) {
>     if (got.severity == fg::Severity::Info) continue;
>     EXPECT_TRUE(totals.count(got.code))
>         << "unexpected " << fg::to_string(got.severity) << " " << got.code << " at #"
>         << got.entity_id << ", line " << got.line << ": " << got.message;
>   }
> }
>
> // Criterion 7: every instance is used, ignored by a stated rule, or reported.
> void expect_accounting(const fg::io::ImportResult& r) {
>   const auto& a = r.accounting;
>   EXPECT_EQ(a.instances, a.used + a.ignored + a.reported);
>   std::uint64_t count = 0, used = 0, ignored = 0, reported = 0;
>   for (const auto& c : r.census) {
>     EXPECT_EQ(c.count, c.used + c.ignored + c.reported) << c.type;
>     count += c.count;
>     used += c.used;
>     ignored += c.ignored;
>     reported += c.reported;
>   }
>   EXPECT_EQ(count, a.instances);
>   EXPECT_EQ(used, a.used);
>   EXPECT_EQ(ignored, a.ignored);
>   EXPECT_EQ(reported, a.reported);
> }
>
> class GeneratedFile : public ::testing::TestWithParam<std::size_t> {};
>
> TEST_P(GeneratedFile, ReadsAsWritten) {
>   const XFile& x = expected_files()[GetParam()];
>   const fg::io::ImportResult r = import(x.name);
>   expect_accounting(r);
>   if (x.instances != 0) EXPECT_EQ(r.accounting.instances, x.instances);
>   expect_diagnostics(r, x);
>   if (!x.parts.empty()) {
>     ASSERT_EQ(r.parts.size(), x.parts.size());
>     for (const XPart& xp : x.parts) {
>       auto it = std::find_if(r.parts.begin(), r.parts.end(),
>                              [&](const fg::io::Part& p) { return p.name == xp.name; });
>       if (it == r.parts.end()) {
>         ADD_FAILURE() << "part \"" << xp.name << "\" is missing";
>         continue;
>       }
>       expect_part(*it, xp, x.group);
>     }
>   }
>   if (!x.occurrences.empty()) expect_assembly(r, x);
> }
>
> std::string file_label(const ::testing::TestParamInfo<std::size_t>& info) {
>   std::string s = expected_files()[info.param].name;
>   s = s.substr(0, s.find('.'));
>   for (char& c : s) {
>     if (!std::isalnum(static_cast<unsigned char>(c))) c = '_';
>   }
>   return s;
> }
>
> INSTANTIATE_TEST_SUITE_P(Reader, GeneratedFile,
>                          ::testing::Range<std::size_t>(0, expected_files().size()), file_label);
>
> // Criterion 4: the same part written in other units is the same part, within the rounding of
> // the conversion.
> TEST(Reader, UnitVariantsAreTheSamePart) {
>   const std::pair<const char*, const char*> pairs[] = {
>       {"box.stp", "box_inch.stp"},
>       {"box.stp", "box_metre.stp"},
>       {"cylinder_seam.stp", "cylinder_inch.stp"},
>       {"cone_frustum.stp", "cone_frustum_inch_deg.stp"},
>       {"bracket.stp", "bracket_inch.stp"}};
>   const auto near = [](double a, double b) {
>     return std::fabs(a - b) <= 1e-13 * std::max({1.0, std::fabs(a), std::fabs(b)});
>   };
>   const auto near3 = [&](const fg::Vec3& a, const fg::Vec3& b) {
>     const double s = std::max({1.0, std::fabs(a.x), std::fabs(a.y), std::fabs(a.z)});
>     return std::fabs(a.x - b.x) <= 1e-13 * s && std::fabs(a.y - b.y) <= 1e-13 * s &&
>            std::fabs(a.z - b.z) <= 1e-13 * s;
>   };
>   for (const auto& [first, second] : pairs) {
>     SCOPED_TRACE(std::string(first) + " and " + second);
>     const auto ra = import(first);
>     const auto rb = import(second);
>     ASSERT_EQ(ra.parts.size(), 1u);
>     ASSERT_EQ(rb.parts.size(), 1u);
>     const fg::brep::Model& a = ra.parts[0].model;
>     const fg::brep::Model& b = rb.parts[0].model;
>     ASSERT_EQ(a.vertices.size(), b.vertices.size());
>     ASSERT_EQ(a.curves.size(), b.curves.size());
>     ASSERT_EQ(a.surfaces.size(), b.surfaces.size());
>     ASSERT_EQ(a.edges.size(), b.edges.size());
>     for (std::size_t i = 0; i < a.vertices.size(); ++i) {
>       EXPECT_TRUE(near3(a.vertices[i].point, b.vertices[i].point)) << "vertex " << i;
>     }
>     for (std::size_t i = 0; i < a.curves.size(); ++i) {
>       EXPECT_EQ(a.curves[i].kind, b.curves[i].kind) << "curve " << i;
>       EXPECT_TRUE(near3(a.curves[i].frame.origin, b.curves[i].frame.origin)) << "curve " << i;
>       EXPECT_TRUE(near(a.curves[i].params[0], b.curves[i].params[0])) << "curve " << i;
>       EXPECT_TRUE(near(a.curves[i].params[1], b.curves[i].params[1])) << "curve " << i;
>     }
>     for (std::size_t i = 0; i < a.surfaces.size(); ++i) {
>       EXPECT_EQ(a.surfaces[i].kind, b.surfaces[i].kind) << "surface " << i;
>       EXPECT_TRUE(near3(a.surfaces[i].frame.origin, b.surfaces[i].frame.origin)) << "surface " << i;
>       EXPECT_TRUE(near(a.surfaces[i].params[0], b.surfaces[i].params[0])) << "surface " << i;
>       EXPECT_TRUE(near(a.surfaces[i].params[1], b.surfaces[i].params[1])) << "surface " << i;
>     }
>     for (std::size_t i = 0; i < a.edges.size(); ++i) {
>       EXPECT_NEAR(a.edges[i].t0, b.edges[i].t0, 1e-12 * std::max(1.0, std::fabs(a.edges[i].t0)));
>       EXPECT_NEAR(a.edges[i].t1, b.edges[i].t1, 1e-12 * std::max(1.0, std::fabs(a.edges[i].t1)));
>     }
>   }
> }
>
> // A file may refer to the same face a hundred thousand times. The reader stops at a budget
> // that an honest file of the same size cannot reach, and says so once.
> // ---------------------------------------------------------------- B-spline surfaces
> // The reader keeps the data of a B-spline surface and a box: the surface lies inside the box of its
> // control points as long as every weight is positive.
> const fg::brep::Surface* spline_surface(const fg::io::ImportResult& r) {
>   const fg::brep::Surface* found = nullptr;
>   int count = 0;
>   for (const fg::io::Part& part : r.parts) {
>     for (const fg::brep::Surface& s : part.model.surfaces) {
>       if (s.kind == fg::brep::SurfaceKind::BSpline) {
>         found = &s;
>         ++count;
>       } else {
>         EXPECT_FALSE(s.boxed) << "only a B-spline surface carries a box";
>       }
>     }
>   }
>   EXPECT_EQ(count, 1);
>   return count == 1 ? found : nullptr;
> }
>
> TEST(Reader, ABSplineSurfaceIsReadWithTheBoxOfItsControlPoints) {
>   struct Case {
>     const char* file;
>     fg::Vec3 lo, hi;
>   };
>   for (const Case& c : {Case{"box_bspline.stp", {-50.0, -50.0, 12.7}, {50.0, 50.0, 12.7}},
>                         Case{"bracket_bspline.stp", {40.0, -1.0, -1.0}, {40.0, 25.0, 5.0}}}) {
>     SCOPED_TRACE(c.file);
>     const fg::io::ImportResult r = import(c.file);
>     const fg::brep::Surface* s = spline_surface(r);
>     ASSERT_NE(s, nullptr);
>     EXPECT_TRUE(s->boxed);
>     EXPECT_EQ(s->box.lo, c.lo);
>     EXPECT_EQ(s->box.hi, c.hi);
>     ASSERT_EQ(s->spline, 0u);
>     ASSERT_EQ(r.parts[0].model.spline_surfaces.size(), 1u);
>     const fg::brep::BSplineSurface& b = r.parts[0].model.spline_surfaces[0];
>     EXPECT_EQ(b.degree_u, 1u);
>     EXPECT_EQ(b.degree_v, 1u);
>     EXPECT_EQ(b.rows, 2u);
>     ASSERT_EQ(b.points.size(), 4u);
>     EXPECT_EQ(b.points[0], c.lo);
>     EXPECT_EQ(b.points[3], c.hi);
>     EXPECT_TRUE(b.weights.empty());
>     EXPECT_EQ(b.knots_u, (std::vector<double>{0.0, 0.0, 1.0, 1.0}));
>     EXPECT_EQ(b.knots_v, b.knots_u);
>     expect_accounting(r);
>   }
>   // The box is in millimetres like everything else: the same numbers read as metres.
>   std::string text = read_file("bracket_bspline.stp");
>   const std::string milli = "SI_UNIT(.MILLI.,.METRE.)";
>   const std::size_t at = text.find(milli);
>   ASSERT_NE(at, std::string::npos);
>   text.replace(at, milli.size(), "SI_UNIT($,.METRE.)");
>   const fg::io::ImportResult metres = fg::step::read(text, "metres.stp", fg::null_job_context());
>   const fg::brep::Surface* s = spline_surface(metres);
>   ASSERT_NE(s, nullptr);
>   ASSERT_TRUE(s->boxed);
>   const fg::Vec3 lo{40000.0, -1000.0, -1000.0};
>   const fg::Vec3 hi{40000.0, 25000.0, 5000.0};
>   EXPECT_LE(fg::norm(s->box.lo - lo), 1e-9);
>   EXPECT_LE(fg::norm(s->box.hi - hi), 1e-9);
> }
>
> // The surface of bracket_bspline.stp, written again with other data. `points` and `weights` are
> // the texts of the two lists; without weights the surface is not rational.
> std::string with_spline_surface(const std::string& points, const std::string& weights) {
>   std::string text = read_file("bracket_bspline.stp");
>   const std::size_t at = text.find("=B_SPLINE_SURFACE_WITH_KNOTS(");
>   const std::size_t end = text.find(";", at);
>   EXPECT_TRUE(at != std::string::npos && end != std::string::npos);
>   if (at == std::string::npos || end == std::string::npos) return text;
>   const std::string knots = "(2,2),(2,2),(0.,1.),(0.,1.),.UNSPECIFIED.";
>   std::string entity;
>   if (weights.empty()) {
>     entity = "=B_SPLINE_SURFACE_WITH_KNOTS('',1,1," + points + ",.PLANE_SURF.,.F.,.F.,.F.," +
>              knots + ")";
>   } else {
>     entity = "=(BOUNDED_SURFACE()B_SPLINE_SURFACE(1,1," + points +
>              ",.PLANE_SURF.,.F.,.F.,.F.)B_SPLINE_SURFACE_WITH_KNOTS(" + knots +
>              ")GEOMETRIC_REPRESENTATION_ITEM()RATIONAL_B_SPLINE_SURFACE(" + weights +
>              ")REPRESENTATION_ITEM('')SURFACE())";
>   }
>   text.replace(at, end - at, entity);
>   return text;
> }
>
> TEST(Reader, ARationalBSplineSurfaceIsReadWithItsWeights) {
>   const std::string grid = "((#35,#36),(#37,#38))";
>   ASSERT_NE(read_file("bracket_bspline.stp").find(grid), std::string::npos);
>   const fg::io::ImportResult r = fg::step::read(with_spline_surface(grid, "((1.,1.),(1.,0.5))"),
>                                                 "rational.stp", fg::null_job_context());
>   const fg::brep::Surface* s = spline_surface(r);
>   ASSERT_NE(s, nullptr);
>   EXPECT_TRUE(s->boxed);
>   EXPECT_EQ(s->box.lo, (fg::Vec3{40.0, -1.0, -1.0}));
>   EXPECT_EQ(s->box.hi, (fg::Vec3{40.0, 25.0, 5.0}));
>   EXPECT_FALSE(r.diagnostics.has_errors());
>   EXPECT_EQ(r.diagnostics.count("step.unsupported_surface"), 0u);
>   ASSERT_EQ(r.parts[0].model.spline_surfaces.size(), 1u);
>   EXPECT_EQ(r.parts[0].model.spline_surfaces[0].weights, (std::vector<double>{1.0, 1.0, 1.0, 0.5}));
>   expect_accounting(r);
> }
>
> TEST(Reader, ABSplineSurfaceOfTooHighADegreeKeepsOnlyItsBox) {
>   std::string text = read_file("bracket_bspline.stp");
>   const std::size_t at = text.find("=B_SPLINE_SURFACE_WITH_KNOTS(");
>   const std::size_t end = text.find(";", at);
>   ASSERT_TRUE(at != std::string::npos && end != std::string::npos);
>   std::string rows;
>   for (int i = 0; i < 18; ++i) {
>     rows += std::string(i == 0 ? "" : ",") + (i < 9 ? "(#35,#36)" : "(#37,#38)");
>   }
>   text.replace(at, end - at,
>                "=B_SPLINE_SURFACE_WITH_KNOTS('',17,1,(" + rows +
>                    "),.PLANE_SURF.,.F.,.F.,.F.,(18,18),(2,2),(0.,1.),(0.,1.),.UNSPECIFIED.)");
>   const fg::io::ImportResult r = fg::step::read(text, "degree17.stp", fg::null_job_context());
>   const fg::brep::Surface* s = spline_surface(r);
>   ASSERT_NE(s, nullptr);
>   EXPECT_TRUE(s->boxed);
>   EXPECT_EQ(s->spline, fg::brep::kNoIndex);
>   EXPECT_EQ(r.diagnostics.count("step.unsupported_surface"), 1u);
>   EXPECT_FALSE(r.diagnostics.has_errors());
>   expect_accounting(r);
> }
>
> TEST(Reader, SweptSurfacesAreReadWithTheirCurveAndWay) {
>   const fg::io::ImportResult r = import("cylinder_swept.stp");
>   ASSERT_EQ(r.parts.size(), 1u);
>   const fg::brep::Model& m = r.parts[0].model;
>   int revolutions = 0;
>   int extrusions = 0;
>   for (const fg::brep::Surface& s : m.surfaces) {
>     const bool turned = s.kind == fg::brep::SurfaceKind::Revolution;
>     if (!turned && s.kind != fg::brep::SurfaceKind::Extrusion) {
>       continue;
>     }
>     ++(turned ? revolutions : extrusions);
>     ASSERT_LT(s.curve, m.curves.size());
>     EXPECT_EQ(m.curves[s.curve].kind,
>               turned ? fg::brep::CurveKind::Line : fg::brep::CurveKind::Circle);
>     EXPECT_EQ(s.frame.z, (fg::Vec3{0.0, 0.0, 1.0}));
>   }
>   EXPECT_EQ(revolutions, 1);
>   EXPECT_EQ(extrusions, 1);
>   EXPECT_FALSE(r.diagnostics.has_errors());
>   expect_accounting(r);
> }
>
> // Whatever keeps the box from being known is said, and then there is no box: a face without one
> // leaves nothing to say about its solid, which is better than a box that might not hold it.
> TEST(Reader, ABSplineSurfaceWhoseDataCannotBeUsedHasNoBox) {
>   const std::string grid = "((#35,#36),(#37,#38))";
>   struct Case {
>     const char* what;
>     std::string points, weights;
>     const char* code;
>   };
>   const Case cases[] = {
>       {"a weight of zero", grid, "((1.,1.),(1.,0.))", "step.invalid_geometry"},
>       {"a negative weight", grid, "((1.,1.),(-2.,1.))", "step.invalid_geometry"},
>       {"too few weights", grid, "((1.,1.))", "step.invalid_geometry"},
>       {"weights in rows of other lengths", grid, "((1.,1.),(1.,1.,1.))", "step.invalid_geometry"},
>       {"a weight that is not a number", grid, "((1.,1.),(1.,.T.))", "step.invalid_instance"},
>       {"rows of different lengths", "((#35,#36),(#37))", "", "step.invalid_geometry"},
>       {"a single row", "((#35,#36))", "", "step.invalid_geometry"},
>       {"no points", "()", "", "step.invalid_instance"},
>       {"a list that is not a grid", "(#35,#36)", "", "step.invalid_instance"},
>       {"something that is not a point", "((#35,#36),(#37,#19))", "", "step.unexpected_type"},
>   };
>   for (const Case& c : cases) {
>     SCOPED_TRACE(c.what);
>     const fg::io::ImportResult r = fg::step::read(with_spline_surface(c.points, c.weights),
>                                                   "unusable.stp", fg::null_job_context());
>     const fg::brep::Surface* s = spline_surface(r);
>     ASSERT_NE(s, nullptr);
>     EXPECT_FALSE(s->boxed);
>     EXPECT_EQ(s->spline, fg::brep::kNoIndex);
>     EXPECT_GE(r.diagnostics.count(c.code), 1u);
>     EXPECT_TRUE(r.diagnostics.has_errors());
>     // The face is still there, with everything else of the part.
>     ASSERT_EQ(r.parts.size(), 1u);
>     EXPECT_EQ(r.parts[0].model.faces.size(), 13u);
>     expect_accounting(r);
>   }
> }
>
> TEST(Reader, AFileThatRepeatsOneFaceHitsTheWorkLimit) {
>   std::string text = read_file("box.stp");
>   const std::size_t at = text.find("=CLOSED_SHELL('',(");
>   ASSERT_NE(at, std::string::npos);
>   const std::size_t open = text.find("(#", at);
>   const std::size_t comma = text.find(',', open);
>   const std::size_t close = text.find("));", open);
>   ASSERT_TRUE(open != std::string::npos && comma != std::string::npos &&
>               close != std::string::npos && comma < close);
>   const std::string face = text.substr(open + 1, comma - open - 1);
>   std::string list;
>   for (int i = 0; i < 100000; ++i) list += (i == 0 ? "" : ",") + face;
>   text.replace(open + 1, close - open - 1, list);
>
>   const fg::io::ImportResult r = fg::step::read(text, "repeated.stp", fg::null_job_context());
>   expect_accounting(r);
>   EXPECT_EQ(r.diagnostics.count("step.limit"), 1u);
>   ASSERT_EQ(r.parts.size(), 1u);
>   EXPECT_LT(r.parts[0].model.faces.size(), 100000u);
>   ASSERT_EQ(r.parts[0].check.solids.size(), 1u);
>   EXPECT_FALSE(r.parts[0].check.solids[0].shells[0].closed);
> }
>
> TEST(Reader, TheImporterRecognizesStepAndRefusesWhatIsTooLarge) {
>   const auto importer = fg::step::make_importer();
>   EXPECT_EQ(importer->info().name, "STEP");
>   fg::io::MemorySource step("box.stp", read_file("box.stp"));
>   EXPECT_TRUE(importer->probe(step).recognized);
>   fg::io::MemorySource other("notes.txt", "these are not the bytes of a STEP file");
>   EXPECT_FALSE(importer->probe(other).recognized);
>
>   const fg::io::ImportResult r = importer->import(step, {}, fg::null_job_context());
>   EXPECT_EQ(r.file.name, "box.stp");
>   EXPECT_EQ(r.file.application_protocol, "AP214");
>   EXPECT_TRUE(r.file.complete);
>   EXPECT_EQ(r.parts.size(), 1u);
>
>   fg::io::ImportOptions small;
>   small.max_bytes = 100;
>   const fg::io::ImportResult refused = importer->import(step, small, fg::null_job_context());
>   EXPECT_EQ(refused.diagnostics.count("io.too_large"), 1u);
>   EXPECT_TRUE(refused.parts.empty());
> }
>
> }  // namespace
> ```
<!-- context:end -->

## Connections
- [[Array_15]] - `imports` [EXTRACTED]
- [[E14 the table of what the test files must read as is one statement for each file; as one initializer it ran MSVC out of heap space (C1060) at the 51st file]] - `rationale_for` [INFERRED]
- [[GeneratedFile]] - `contains` [EXTRACTED]
- [[P1 criterion 3 geometry within one unit in the last place]] - `implements` [INFERRED]
- [[P1 criterion 4 units (the mm, inch and metre models agree)]] - `implements` [INFERRED]
- [[P1 criterion 5 topology checks (closed, oriented, genus; damaged models report their defect)]] - `implements` [INFERRED]
- [[P1 criterion 6 assemblies (tree and transforms, both mechanisms)]] - `implements` [INFERRED]
- [[P1 criterion 7 nothing skipped silently (instances = used + ignored + reported)]] - `implements` [INFERRED]
- [[P1 criterion 8 the measured tolerance equals the constructed displacement]] - `implements` [INFERRED]
- [[P1 tests by module]] - `implements` [INFERRED]
- [[TEST()_3]] - `contains` [EXTRACTED]
- [[TEST_P()_1]] - `contains` [EXTRACTED]
- [[XCoEdge]] - `contains` [EXTRACTED]
- [[XDiag]] - `contains` [EXTRACTED]
- [[XEdge]] - `contains` [EXTRACTED]
- [[XFace]] - `contains` [EXTRACTED]
- [[XFile]] - `contains` [EXTRACTED]
- [[XGeo]] - `contains` [EXTRACTED]
- [[XLoop]] - `contains` [EXTRACTED]
- [[XOcc]] - `contains` [EXTRACTED]
- [[XPart]] - `contains` [EXTRACTED]
- [[XShell]] - `contains` [EXTRACTED]
- [[XSolid]] - `contains` [EXTRACTED]
- [[XV3]] - `contains` [EXTRACTED]
- [[XVertex]] - `contains` [EXTRACTED]
- [[add_file()]] - `contains` [EXTRACTED]
- [[algorithm]] - `imports` [EXTRACTED]
- [[all_files()]] - `contains` [EXTRACTED]
- [[brepmodel.h]] - `imports` [EXTRACTED]
- [[by_entity()]] - `contains` [EXTRACTED]
- [[cctype]] - `imports` [EXTRACTED]
- [[cmath]] - `imports` [EXTRACTED]
- [[cstdint]] - `imports` [EXTRACTED]
- [[expect_accounting()]] - `contains` [EXTRACTED]
- [[expect_assembly()]] - `contains` [EXTRACTED]
- [[expect_diagnostics()]] - `contains` [EXTRACTED]
- [[expect_geometry()]] - `contains` [EXTRACTED]
- [[expect_part()]] - `contains` [EXTRACTED]
- [[expect_vec()]] - `contains` [EXTRACTED]
- [[expected_files()]] - `contains` [EXTRACTED]
- [[expected_models.inc]] - `imports` [EXTRACTED]
- [[fg_tests smoke, core, part21, reader, reader fuzz, real files, spline, API, report, CLI, interval, primitive, graph, compile, evaluator, kernel, face set, solid leaf, assembly, determinism, s_6b2dce06]] - `references` [EXTRACTED]
- [[file_label()]] - `contains` [EXTRACTED]
- [[fstream]] - `imports` [EXTRACTED]
- [[gtest]] - `imports` [EXTRACTED]
- [[has_frame()]] - `contains` [EXTRACTED]
- [[import()]] - `contains` [EXTRACTED]
- [[importer.h]] - `imports` [EXTRACTED]
- [[is_zero()]] - `contains` [EXTRACTED]
- [[job.h]] - `imports` [EXTRACTED]
- [[map_21]] - `imports` [EXTRACTED]
- [[read_file()_3]] - `contains` [EXTRACTED]
- [[reader.h]] - `imports` [EXTRACTED]
- [[same_cycle()]] - `contains` [EXTRACTED]
- [[scale_of()]] - `contains` [EXTRACTED]
- [[set_12]] - `imports` [EXTRACTED]
- [[source.h]] - `imports` [EXTRACTED]
- [[spline_surface()]] - `contains` [EXTRACTED]
- [[sstream]] - `imports` [EXTRACTED]
- [[string_148]] - `imports` [EXTRACTED]
- [[tessellate.h]] - `imports` [EXTRACTED]
- [[vector_167]] - `imports` [EXTRACTED]
- [[with_spline_surface()]] - `contains` [EXTRACTED]
- [[within_ulp()]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_213
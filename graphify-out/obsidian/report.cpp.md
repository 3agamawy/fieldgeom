---
source_file: "src/io/report.cpp"
type: "code"
community: "Community 50"
location: "L1"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_50
---

# report.cpp

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

File [src/io/report.cpp](vscode://file/C:/Users/3agamawy/fieldgeom/src/io/report.cpp) · 600 lines

Recent commits:

- 2026-12-06 · `4be2b1e89` · step, brep: read hyperbolas and parabolas, read B-spline edge curves as known geometry
- 2026-12-03 · `1f4a21ed9` · P1: inspection report, engine facade, fg inspect and fg view

> [!abstract]- Full source (600 lines)
> ```cpp
> #include "fieldgeom/io/report.h"
>
> #include <algorithm>
> #include <cstdio>
>
> #include "fieldgeom/core/json.h"
>
> namespace fg::io {
> namespace {
>
> constexpr std::uint64_t kMaxNodes = 1'000'000;         // of the expanded assembly tree
> constexpr std::uint64_t kPlacingBudget = 200'000'000;  // points moved for the total box
>
> struct Totals {
>   std::uint64_t solids = 0, shells = 0, closed_solids = 0, open_shells = 0;
>   std::uint64_t faces = 0, edges = 0, vertices = 0, faces_not_exact = 0;
>   std::uint64_t faces_by_kind[brep::kSurfaceKindCount] = {};
>   std::uint64_t edges_by_kind[brep::kCurveKindCount] = {};
>   std::uint64_t faces_beyond_edges = 0, edges_not_measured = 0, unmeasured = 0;
>   double measured_tolerance = 0.0;
> };
>
> bool closed(const brep::SolidCheck& c) {
>   return !c.shells.empty() &&
>          std::all_of(c.shells.begin(), c.shells.end(), [](const auto& s) { return s.closed; });
> }
>
> Totals totals_of(const ImportResult& r, const ModelExtent& x) {
>   Totals t;
>   for (std::size_t p = 0; p < r.parts.size(); ++p) {
>     const Part& part = r.parts[p];
>     t.solids += part.model.solids.size();
>     t.faces += part.model.faces.size();
>     t.edges += part.model.edges.size();
>     t.vertices += part.model.vertices.size();
>     for (const brep::Face& f : part.model.faces) {
>       t.faces_not_exact += brep::is_exact(part.model, f) ? 0 : 1;
>     }
>     t.measured_tolerance = std::max(t.measured_tolerance, part.check.measured_tolerance);
>     for (const brep::SolidCheck& c : part.check.solids) {
>       t.shells += c.shells.size();
>       t.closed_solids += closed(c) ? 1 : 0;
>       for (const brep::ShellCheck& s : c.shells) t.open_shells += s.closed ? 0 : 1;
>       for (int k = 0; k < brep::kSurfaceKindCount; ++k) t.faces_by_kind[k] += c.faces_by_kind[k];
>       for (int k = 0; k < brep::kCurveKindCount; ++k) t.edges_by_kind[k] += c.edges_by_kind[k];
>       t.unmeasured += c.unmeasured;
>     }
>     if (p < x.solids.size()) {
>       for (const brep::Extent& e : x.solids[p]) {
>         t.faces_beyond_edges += e.faces_beyond_edges;
>         t.edges_not_measured += e.edges_not_measured;
>       }
>     }
>   }
>   return t;
> }
>
> // ---------------------------------------------------------------------------------------- JSON
>
> void vec(JsonWriter& j, Vec3 v) {
>   j.begin_array(true).number(v.x).number(v.y).number(v.z).end_array();
> }
>
> void box(JsonWriter& j, const brep::Extent& e) {
>   if (!e.valid) {
>     j.null();
>     return;
>   }
>   j.begin_object(true);
>   j.key("min");
>   vec(j, e.min);
>   j.key("max");
>   vec(j, e.max);
>   j.key("size");
>   vec(j, e.max - e.min);
>   j.end_object();
> }
>
> template <typename Count>
> void faces_by_kind(JsonWriter& j, const Count* counts) {
>   j.begin_object(true);
>   for (int k = 0; k < brep::kSurfaceKindCount; ++k) {
>     j.key(brep::to_string(static_cast<brep::SurfaceKind>(k))).count(counts[k]);
>   }
>   j.end_object();
> }
>
> template <typename Count>
> void edges_by_kind(JsonWriter& j, const Count* counts) {
>   j.begin_object(true);
>   for (const brep::CurveKind kind : brep::kCurveKindOrder) {
>     j.key(brep::to_string(kind)).count(counts[static_cast<int>(kind)]);
>   }
>   j.end_object();
> }
>
> void source(JsonWriter& j, const SourceRef& s) {
>   j.key("id").count(s.entity_id);
>   j.key("type").text(s.entity_type);
> }
>
> void write_file(JsonWriter& j, const FileInfo& f) {
>   j.key("file").begin_object();
>   j.key("name").text(base_name(f.name));
>   j.key("format").text(f.format);
>   j.key("bytes").count(f.bytes);
>   j.key("lines").count(f.lines);
>   j.key("schemas").begin_array(true);
>   for (const std::string& s : f.schemas) j.text(s);
>   j.end_array();
>   j.key("application_protocol").text(f.application_protocol);
>   j.key("originating_system").text(f.originating_system);
>   j.key("preprocessor").text(f.preprocessor);
>   j.key("time_stamp").text(f.time_stamp);
>   j.key("complete").flag(f.complete);
>   j.end_object();
> }
>
> void write_summary(JsonWriter& j, const ImportResult& r, const ModelExtent& x, const Totals& t) {
>   j.key("summary").begin_object();
>   j.key("parts").count(r.parts.size());
>   j.key("solids").count(t.solids);
>   j.key("solids_closed").count(t.closed_solids);
>   j.key("faces").count(t.faces);
>   j.key("edges").count(t.edges);
>   j.key("vertices").count(t.vertices);
>   j.key("faces_by_kind");
>   faces_by_kind(j, t.faces_by_kind);
>   j.key("edges_by_kind");
>   edges_by_kind(j, t.edges_by_kind);
>   j.key("faces_not_exact").count(t.faces_not_exact);
>   j.key("measured_tolerance_mm").number(t.measured_tolerance);
>   j.key("edge_uses_not_measured_for_tolerance").count(t.unmeasured);
>   j.key("box_mm");
>   box(j, x.total);
>   j.key("box").begin_object();
>   j.key("spline_tolerance_mm").number(x.chord_tolerance);
>   j.key("faces_beyond_edges").count(t.faces_beyond_edges);
>   j.key("edges_not_measured").count(t.edges_not_measured);
>   j.key("placed_parts").count(x.placed_parts);
>   j.key("tight").flag(x.tight);
>   j.key("complete").flag(x.complete);
>   j.end_object();
>   j.key("errors").count(r.diagnostics.total(Severity::Error));
>   j.key("warnings").count(r.diagnostics.total(Severity::Warning));
>   j.key("infos").count(r.diagnostics.total(Severity::Info));
>   j.end_object();
> }
>
> void write_shell(JsonWriter& j, const brep::Shell& shell, const brep::ShellCheck& c) {
>   j.begin_object(true);
>   j.key("id").count(shell.source.entity_id);
>   j.key("void").flag(shell.is_void);
>   j.key("closed").flag(c.closed);
>   j.key("genus").integer(c.genus);
>   j.key("vertices").count(c.vertices);
>   j.key("edges").count(c.edges);
>   j.key("faces").count(c.faces);
>   j.key("loops").count(c.loops);
>   j.key("pieces").count(c.pieces);
>   j.key("open_loops").count(c.open_loops);
>   j.key("boundary_edges").count(c.boundary_edges);
>   j.key("nonmanifold_edges").count(c.nonmanifold_edges);
>   j.key("misoriented_edges").count(c.misoriented_edges);
>   j.key("incomplete_faces").count(c.incomplete_faces);
>   j.end_object();
> }
>
> void write_parts(JsonWriter& j, const ImportResult& r, const ModelExtent& x) {
>   j.key("parts").begin_array();
>   for (std::size_t p = 0; p < r.parts.size(); ++p) {
>     const Part& part = r.parts[p];
>     j.begin_object();
>     j.key("name").text(part.name);
>     source(j, part.source);
>     j.key("units").begin_object(true);
>     j.key("length").text(part.units.length_name);
>     j.key("length_to_mm").number(part.units.length_to_mm);
>     j.key("angle").text(part.units.angle_name);
>     j.key("angle_to_rad").number(part.units.angle_to_rad);
>     j.key("stated").flag(part.units.stated);
>     j.end_object();
>     j.key("stated_tolerance_mm");
>     if (part.stated_tolerance < 0.0) {
>       j.null();
>     } else {
>       j.number(part.stated_tolerance);
>     }
>     j.key("measured_tolerance_mm").number(part.check.measured_tolerance);
>     j.key("faces").count(part.model.faces.size());
>     j.key("edges").count(part.model.edges.size());
>     j.key("vertices").count(part.model.vertices.size());
>     j.key("solids").begin_array();
>     for (std::size_t s = 0; s < part.model.solids.size(); ++s) {
>       const brep::Solid& solid = part.model.solids[s];
>       static const brep::SolidCheck kNoCheck;
>       const brep::SolidCheck& c = s < part.check.solids.size() ? part.check.solids[s] : kNoCheck;
>       static const brep::Extent kNoExtent;
>       const brep::Extent& e =
>           p < x.solids.size() && s < x.solids[p].size() ? x.solids[p][s] : kNoExtent;
>       j.begin_object();
>       j.key("name").text(solid.name);
>       source(j, solid.source);
>       j.key("closed").flag(closed(c));
>       j.key("box_mm");
>       box(j, e);
>       j.key("faces_beyond_edges").count(e.faces_beyond_edges);
>       j.key("edges_not_measured").count(e.edges_not_measured);
>       j.key("measured_tolerance_mm").number(c.measured_tolerance);
>       j.key("edge_uses_not_measured_for_tolerance").count(c.unmeasured);
>       j.key("faces_by_kind");
>       faces_by_kind(j, c.faces_by_kind);
>       j.key("edges_by_kind");
>       edges_by_kind(j, c.edges_by_kind);
>       j.key("shells").begin_array();
>       for (std::size_t k = 0; k < solid.shells.size() && k < c.shells.size(); ++k) {
>         write_shell(j, solid.shells[k], c.shells[k]);
>       }
>       j.end_array();
>       j.end_object();
>     }
>     j.end_array();
>     j.end_object();
>   }
>   j.end_array();
> }
>
> void write_assembly(JsonWriter& j, const Assembly& a) {
>   j.key("assembly").begin_object();
>   j.key("roots").begin_array(true);
>   for (std::uint32_t root : a.roots) j.count(root);
>   j.end_array();
>   j.key("components").begin_array();
>   for (const Component& c : a.components) {
>     j.begin_object(c.children.empty());
>     j.key("name").text(c.name);
>     source(j, c.source);
>     j.key("part");
>     if (c.part < 0) {
>       j.null();
>     } else {
>       j.integer(c.part);
>     }
>     j.key("children").begin_array();
>     for (const Occurrence& o : c.children) {
>       j.begin_object(true);
>       j.key("component").count(o.component);
>       j.key("name").text(o.name);
>       source(j, o.source);
>       j.key("to_parent").begin_object();
>       j.key("origin");
>       vec(j, o.to_parent.origin);
>       j.key("x");
>       vec(j, o.to_parent.x);
>       j.key("y");
>       vec(j, o.to_parent.y);
>       j.key("z");
>       vec(j, o.to_parent.z);
>       j.end_object();
>       j.end_object();
>     }
>     j.end_array();
>     j.end_object();
>   }
>   j.end_array();
>   j.end_object();
> }
>
> void write_census(JsonWriter& j, const ImportResult& r) {
>   j.key("census").begin_array();
>   for (const CensusEntry& c : r.census) {
>     j.begin_object(true);
>     j.key("type").text(c.type);
>     j.key("treatment").text(to_string(c.treatment));
>     j.key("kind").text(c.kind);
>     j.key("count").count(c.count);
>     j.key("used").count(c.used);
>     j.key("ignored").count(c.ignored);
>     j.key("reported").count(c.reported);
>     j.end_object();
>   }
>   j.end_array();
>   j.key("accounting").begin_object(true);
>   j.key("instances").count(r.accounting.instances);
>   j.key("used").count(r.accounting.used);
>   j.key("ignored").count(r.accounting.ignored);
>   j.key("reported").count(r.accounting.reported);
>   j.end_object();
> }
>
> void write_diagnostics(JsonWriter& j, const Diagnostics& d) {
>   j.key("diagnostics").begin_object();
>   j.key("by_code").begin_array();
>   for (const Diagnostics::CodeCount& c : d.by_code()) {
>     j.begin_object(true);
>     j.key("code").text(c.code);
>     j.key("count").count(c.total);
>     j.key("listed").count(c.kept);
>     j.end_object();
>   }
>   j.end_array();
>   j.key("items").begin_array();
>   for (const Diagnostic& i : d.items()) {
>     j.begin_object(true);
>     j.key("severity").text(to_string(i.severity));
>     j.key("code").text(i.code);
>     j.key("id").count(i.entity_id);
>     j.key("type").text(i.entity_type);
>     j.key("line").count(i.line);
>     j.key("message").text(i.message);
>     j.key("effect").text(i.effect);
>     j.end_object();
>   }
>   j.end_array();
>   j.end_object();
> }
>
> // ---------------------------------------------------------------------------------------- text
>
> std::string num(double v) {
>   char buffer[48];
>   std::snprintf(buffer, sizeof buffer, "%.4f", v == 0.0 ? 0.0 : v);
>   std::string s = buffer;
>   while (s.back() == '0') s.pop_back();
>   if (s.back() == '.') s.pop_back();
>   return s == "-0" ? "0" : s;
> }
>
> std::string small(double v) {
>   char buffer[48];
>   std::snprintf(buffer, sizeof buffer, "%.3g", v);
>   return buffer;
> }
>
> std::string point(Vec3 v) { return "(" + num(v.x) + ", " + num(v.y) + ", " + num(v.z) + ")"; }
>
> std::string box_text(const brep::Extent& e) {
>   if (!e.valid) return "none: there is nothing to measure";
>   const Vec3 size = e.max - e.min;
>   return "min " + point(e.min) + "  max " + point(e.max) + "  size " + num(size.x) + " x " +
>          num(size.y) + " x " + num(size.z);
> }
>
> std::string many(std::uint64_t n, const char* one, const char* more) {
>   return std::to_string(n) + " " + (n == 1 ? one : more);
> }
>
> template <typename Count, typename Name>
> std::string kinds(const Count* counts, int n, Name name) {
>   std::string out;
>   for (int k = 0; k < n; ++k) {
>     if (counts[k] == 0) continue;
>     if (!out.empty()) out += ", ";
>     out += std::to_string(counts[k]) + " " + name(k);
>   }
>   return out.empty() ? "none" : out;
> }
>
> const char* surface_name(int k) { return brep::to_string(static_cast<brep::SurfaceKind>(k)); }
>
> template <typename Count>
> std::string curve_kinds(const Count* counts) {
>   std::string out;
>   for (const brep::CurveKind kind : brep::kCurveKindOrder) {
>     const Count n = counts[static_cast<int>(kind)];
>     if (n == 0) continue;
>     if (!out.empty()) out += ", ";
>     out += std::to_string(n) + " " + brep::to_string(kind);
>   }
>   return out.empty() ? "none" : out;
> }
>
> }  // namespace
>
> ModelExtent measure(const ImportResult& r, double chord_tolerance) {
>   ModelExtent out;
>   out.chord_tolerance = chord_tolerance;
>   std::vector<std::vector<brep::Reach>> reach(r.parts.size());
>   out.solids.resize(r.parts.size());
>   for (std::size_t p = 0; p < r.parts.size(); ++p) {
>     const brep::Model& m = r.parts[p].model;
>     for (const brep::Solid& s : m.solids) {
>       reach[p].push_back(brep::reach_of(m, s, chord_tolerance));
>       out.solids[p].push_back(brep::extent_of(reach[p].back(), Transform{}));
>     }
>   }
>   // Every part wherever the assembly places it. A part that is placed very often is taken by
>   // the corners of its solids' boxes once the budget is spent.
>   std::uint64_t budget = kPlacingBudget;
>   std::vector<char> placed(r.parts.size(), 0);
>   const auto place = [&](std::size_t p, const Transform& t) {
>     placed[p] = 1;
>     if (!reach[p].empty()) ++out.placed_parts;
>     for (std::size_t s = 0; s < reach[p].size(); ++s) {
>       const brep::Reach& rc = reach[p][s];
>       const std::uint64_t cost = rc.points.size() + 8 * rc.arcs.size() + 1;
>       if (cost <= budget) {
>         budget -= cost;
>         brep::merge(out.total, brep::extent_of(rc, t));
>         continue;
>       }
>       out.tight = false;
>       const brep::Extent& own = out.solids[p][s];
>       if (!own.valid) continue;
>       brep::Reach corners;
>       for (int i = 0; i < 8; ++i) {
>         corners.points.push_back({(i & 1) ? own.max.x : own.min.x, (i & 2) ? own.max.y : own.min.y,
>                                   (i & 4) ? own.max.z : own.min.z});
>       }
>       brep::merge(out.total, brep::extent_of(corners, t));
>     }
>   };
>   out.complete = visit(r.assembly, kMaxNodes, [&](const Placed& node) {
>     const std::int32_t part = r.assembly.components[node.component].part;
>     if (part >= 0 && static_cast<std::size_t>(part) < r.parts.size()) {
>       place(static_cast<std::size_t>(part), node.to_root);
>     }
>   });
>   // A part that no component places stands where it is.
>   for (std::size_t p = 0; p < r.parts.size(); ++p) {
>     if (!placed[p]) place(p, Transform{});
>   }
>   // The counts of the total take every solid once, however often it is placed.
>   out.total.faces_beyond_edges = 0;
>   out.total.edges_not_measured = 0;
>   for (const std::vector<brep::Extent>& part : out.solids) {
>     for (const brep::Extent& e : part) {
>       out.total.faces_beyond_edges += e.faces_beyond_edges;
>       out.total.edges_not_measured += e.edges_not_measured;
>     }
>   }
>   return out;
> }
>
> std::string report_json(const ImportResult& r, const ModelExtent& x) {
>   const Totals t = totals_of(r, x);
>   JsonWriter j;
>   j.begin_object();
>   j.key("report_version").integer(kReportVersion);
>   write_file(j, r.file);
>   write_summary(j, r, x, t);
>   write_parts(j, r, x);
>   write_assembly(j, r.assembly);
>   write_census(j, r);
>   write_diagnostics(j, r.diagnostics);
>   j.end_object();
>   return j.take();
> }
>
> std::string report_text(const ImportResult& r, const ModelExtent& x) {
>   const Totals t = totals_of(r, x);
>   const FileInfo& f = r.file;
>   std::string o;
>   const auto line = [&](const std::string& s) { o += s + "\n"; };
>
>   line(std::string(base_name(f.name)) + ": " + f.format +
>        (f.application_protocol.empty() ? "" : ", " + f.application_protocol) + ", " +
>        many(r.accounting.instances, "instance", "instances") + " on " +
>        many(f.lines, "line", "lines") + ", " + many(f.bytes, "byte", "bytes"));
>   if (!f.originating_system.empty() || !f.preprocessor.empty()) {
>     line("  written by: " + f.originating_system +
>          (f.preprocessor.empty() ? "" : " (" + f.preprocessor + ")"));
>   }
>   for (const std::string& s : f.schemas) line("  schema: " + s);
>   if (!f.complete) line("  THE FILE IS NOT COMPLETE: its end was not reached in good order");
>   if (r.cancelled) line("  READING WAS CANCELLED: this report is not complete");
>
>   line("");
>   line("Model: " + many(r.parts.size(), "part", "parts") + ", " +
>        many(t.solids, "solid", "solids") + " (" + std::to_string(t.closed_solids) + " closed), " +
>        many(t.faces, "face", "faces") + ", " + many(t.edges, "edge", "edges") + ", " +
>        many(t.vertices, "vertex", "vertices"));
>   line("  faces: " + kinds(t.faces_by_kind, brep::kSurfaceKindCount, surface_name));
>   line("  edges: " + curve_kinds(t.edges_by_kind));
>   if (t.faces_not_exact != 0) {
>     line("  " + many(t.faces_not_exact, "face is", "faces are") +
>          " not evaluated exactly yet (a surface or an edge curve that is read later)");
>   }
>   line("  bounding box (mm): " + box_text(x.total));
>   if (x.total.valid) {
>     line("    of vertices and edges: exact along lines, circles and ellipses, within " +
>          num(x.chord_tolerance) + " mm along B-spline edges");
>   }
>   if (t.faces_beyond_edges != 0) {
>     line("    " + many(t.faces_beyond_edges, "face", "faces") +
>          " on spheres, tori or surfaces that are not exact can reach beyond their edges:" +
>          " the box may be too small");
>   }
>   if (t.edges_not_measured != 0) {
>     line("    " + many(t.edges_not_measured, "edge", "edges") +
>          " could not be measured: only their ends are in the box");
>   }
>   if (!x.tight) line("    so much is placed that the total box may be too large");
>   if (!x.complete) line("    the assembly has more nodes than were visited: the box is partial");
>   line("  largest gap measured between pieces the file joins: " + small(t.measured_tolerance) +
>        " mm");
>
>   line("");
>   line("Parts:");
>   if (r.parts.empty()) line("  none");
>   for (std::size_t p = 0; p < r.parts.size(); ++p) {
>     const Part& part = r.parts[p];
>     line("  " + std::to_string(p + 1) + ". \"" + part.name + "\"  #" +
>          std::to_string(part.source.entity_id) + " " + std::string(part.source.entity_type));
>     line("     units: " + part.units.length_name + " (1 = " + small(part.units.length_to_mm) +
>          " mm), " + part.units.angle_name +
>          (part.units.stated ? "" : "  NOT STATED BY THE FILE: assumed"));
>     line("     tolerance: " +
>          (part.stated_tolerance < 0.0 ? std::string("not stated")
>                                       : "stated " + small(part.stated_tolerance) + " mm") +
>          ", measured " + small(part.check.measured_tolerance) + " mm");
>     for (std::size_t s = 0; s < part.model.solids.size(); ++s) {
>       const brep::Solid& solid = part.model.solids[s];
>       std::string text =
>           "     solid \"" + solid.name + "\" #" + std::to_string(solid.source.entity_id) + ": ";
>       if (s < part.check.solids.size()) {
>         const brep::SolidCheck& c = part.check.solids[s];
>         text += closed(c) ? "closed" : "NOT CLOSED";
>         if (!c.shells.empty() && c.shells[0].genus >= 0) {
>           text += ", genus " + std::to_string(c.shells[0].genus);
>         }
>         if (c.shells.size() > 1) text += ", " + many(c.shells.size() - 1, "void", "voids");
>         std::uint64_t faces = 0;
>         std::uint64_t edges = 0;
>         for (const brep::ShellCheck& sh : c.shells) {
>           faces += sh.faces;
>           edges += sh.edges;
>         }
>         text += ", " + many(faces, "face", "faces") + ", " + many(edges, "edge", "edges");
>       }
>       line(text);
>       if (p < x.solids.size() && s < x.solids[p].size()) {
>         line("       box (mm): " + box_text(x.solids[p][s]));
>       }
>     }
>   }
>
>   line("");
>   line("Assembly: " + many(r.assembly.components.size(), "component", "components") + ", " +
>        many(x.placed_parts, "placed part", "placed parts"));
>   const bool whole = visit(r.assembly, 60, [&](const Placed& node) {
>     const Component& c = r.assembly.components[node.component];
>     std::string text(2 + 2 * node.path.size(), ' ');
>     text += node.path.empty() ? "\"" + c.name + "\"" : "\"" + node.path.back()->name + "\"";
>     if (!node.path.empty() && c.name != node.path.back()->name) text += " = \"" + c.name + "\"";
>     if (c.part >= 0) text += "  [part " + std::to_string(c.part + 1) + "]";
>     if (!node.path.empty()) text += "  at " + point(node.to_root.origin);
>     line(text);
>   });
>   if (!whole) line("  ... and more: the whole tree is in the JSON report");
>
>   line("");
>   line("Entities: " + std::to_string(r.accounting.instances) + " = " +
>        std::to_string(r.accounting.used) + " read + " + std::to_string(r.accounting.ignored) +
>        " ignored by design + " + std::to_string(r.accounting.reported) + " reported");
>   bool any = false;
>   for (const CensusEntry& c : r.census) {
>     const bool left_out = c.treatment == Treatment::Deferred ||
>                           c.treatment == Treatment::Unsupported ||
>                           c.treatment == Treatment::Unknown || c.reported != 0;
>     if (!left_out) continue;
>     if (!any) line("  not converted, not known, or reported:");
>     any = true;
>     line("    " + std::to_string(c.count) + " x " + c.type + ": " + to_string(c.treatment) +
>          (c.kind.empty() || c.treatment == Treatment::Read ? "" : " (" + c.kind + ")") +
>          (c.reported != 0 ? ", " + std::to_string(c.reported) + " reported" : ""));
>   }
>   if (!any) line("  every type in the file is read or ignored by design");
>
>   line("");
>   const Diagnostics& d = r.diagnostics;
>   line("Diagnostics: " + many(d.total(Severity::Error), "error", "errors") + ", " +
>        many(d.total(Severity::Warning), "warning", "warnings") + ", " +
>        many(d.total(Severity::Info), "note", "notes"));
>   for (const Diagnostics::CodeCount& c : d.by_code()) {
>     line("  " + std::to_string(c.total) + " x " + c.code);
>   }
>   std::uint64_t listed = 0;
>   std::uint64_t held_back = 0;
>   for (const Severity wanted : {Severity::Error, Severity::Warning}) {
>     for (const Diagnostic& i : d.items()) {
>       if (i.severity != wanted) continue;
>       if (listed >= 40) {
>         ++held_back;
>         continue;
>       }
>       ++listed;
>       line(std::string("  ") + to_string(i.severity) + " " + i.code +
>            (i.entity_id != 0 ? " #" + std::to_string(i.entity_id) : "") +
>            (i.line != 0 ? " line " + std::to_string(i.line) : "") + ": " + i.message +
>            (i.effect.empty() ? "" : " -> " + i.effect));
>     }
>   }
>   if (held_back != 0) {
>     line("  ... and " + std::to_string(held_back) + " more: all are in the JSON report");
>   }
>   return o;
> }
>
> }  // namespace fg::io
> ```
<!-- context:end -->

## Connections
- [[One static library, fieldgeom, with sources grouped by module; the layering test, not separate targets, checks which module may include which]] - `references` [EXTRACTED]
- [[Totals]] - `contains` [EXTRACTED]
- [[algorithm]] - `imports` [EXTRACTED]
- [[box()_3]] - `contains` [EXTRACTED]
- [[box_text()]] - `contains` [EXTRACTED]
- [[closed()]] - `contains` [EXTRACTED]
- [[cstdio]] - `imports` [EXTRACTED]
- [[curve_kinds()]] - `contains` [EXTRACTED]
- [[edges_by_kind()]] - `contains` [EXTRACTED]
- [[faces_by_kind()]] - `contains` [EXTRACTED]
- [[json.h]] - `imports` [EXTRACTED]
- [[kinds()_1]] - `contains` [EXTRACTED]
- [[many()]] - `contains` [EXTRACTED]
- [[measure()_1]] - `contains` [EXTRACTED]
- [[num()]] - `contains` [EXTRACTED]
- [[point()_3]] - `contains` [EXTRACTED]
- [[report.h]] - `imports` [EXTRACTED]
- [[report_json()]] - `contains` [EXTRACTED]
- [[report_text()]] - `contains` [EXTRACTED]
- [[small()]] - `contains` [EXTRACTED]
- [[source()]] - `contains` [EXTRACTED]
- [[surface_name()]] - `contains` [EXTRACTED]
- [[totals_of()]] - `contains` [EXTRACTED]
- [[vec()_1]] - `contains` [EXTRACTED]
- [[write_assembly()_1]] - `contains` [EXTRACTED]
- [[write_census()]] - `contains` [EXTRACTED]
- [[write_diagnostics()]] - `contains` [EXTRACTED]
- [[write_file()]] - `contains` [EXTRACTED]
- [[write_parts()_1]] - `contains` [EXTRACTED]
- [[write_shell()]] - `contains` [EXTRACTED]
- [[write_summary()]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_50
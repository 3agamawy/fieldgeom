---
source_file: "src/step/reader.cpp"
type: "code"
community: "Community 239"
location: "L1"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_239
---

# reader.cpp

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

File [src/step/reader.cpp](vscode://file/C:/Users/3agamawy/fieldgeom/src/step/reader.cpp) · 657 lines

Recent commits:

- 2026-12-08 · `596a825f1` · Freeform faces: B-spline surfaces and surfaces of revolution and extrusion get exact-bound distances
- 2026-12-06 · `4be2b1e89` · step, brep: read hyperbolas and parabolas, read B-spline edge curves as known geometry
- 2026-12-05 · `83f8c787e` · step reader: a B-spline surface keeps the box of its control points
- 2026-12-03 · `936aa5bdc` · P1: exact boxes along arcs, saved views are not placements, census kinds
- 2026-12-03 · `2e072c142` · P1: B-spline edge curves read as data, edges as polylines, extents
- 2026-12-03 · `02b021fff` · P1: 10,000 corrupted copies through the whole reader, and the crash they found
- 2026-12-03 · `db82070d0` · P1 (in progress): STEP reader, B-rep checks and importer interface

> [!abstract]- Full source (657 lines)
> ```cpp
> #include "fieldgeom/step/reader.h"
>
> #include <algorithm>
> #include <map>
> #include <utility>
>
> #include "fieldgeom/brep/check.h"
> #include "fieldgeom/io/source.h"
> #include "reader_impl.h"
>
> namespace fg::step {
>
> Attrs::Attrs() {
>   const Schema& s = Schema::get();
>   item_name = s.attr(Ent::REPRESENTATION_ITEM, "name");
>   coordinates = s.attr(Ent::CARTESIAN_POINT, "coordinates");
>   direction_ratios = s.attr(Ent::DIRECTION, "direction_ratios");
>   vector_orientation = s.attr(Ent::VECTOR, "orientation");
>   location = s.attr(Ent::PLACEMENT, "location");
>   axis = s.attr(Ent::AXIS2_PLACEMENT_3D, "axis");
>   ref_direction = s.attr(Ent::AXIS2_PLACEMENT_3D, "ref_direction");
>   line_pnt = s.attr(Ent::LINE, "pnt");
>   line_dir = s.attr(Ent::LINE, "dir");
>   conic_position = s.attr(Ent::CONIC, "position");
>   circle_radius = s.attr(Ent::CIRCLE, "radius");
>   semi_axis_1 = s.attr(Ent::ELLIPSE, "semi_axis_1");
>   semi_axis_2 = s.attr(Ent::ELLIPSE, "semi_axis_2");
>   semi_axis = s.attr(Ent::HYPERBOLA, "semi_axis");
>   semi_imag_axis = s.attr(Ent::HYPERBOLA, "semi_imag_axis");
>   focal_dist = s.attr(Ent::PARABOLA, "focal_dist");
>   basis_curve = s.attr(Ent::TRIMMED_CURVE, "basis_curve");
>   curve_3d = s.attr(Ent::SURFACE_CURVE, "curve_3d");
>   spline_degree = s.attr(Ent::B_SPLINE_CURVE, "degree");
>   control_points_list = s.attr(Ent::B_SPLINE_CURVE, "control_points_list");
>   knot_multiplicities = s.attr(Ent::B_SPLINE_CURVE_WITH_KNOTS, "knot_multiplicities");
>   spline_knots = s.attr(Ent::B_SPLINE_CURVE_WITH_KNOTS, "knots");
>   weights_data = s.attr(Ent::RATIONAL_B_SPLINE_CURVE, "weights_data");
>   surface_u_degree = s.attr(Ent::B_SPLINE_SURFACE, "u_degree");
>   surface_v_degree = s.attr(Ent::B_SPLINE_SURFACE, "v_degree");
>   surface_points = s.attr(Ent::B_SPLINE_SURFACE, "control_points_list");
>   surface_weights = s.attr(Ent::RATIONAL_B_SPLINE_SURFACE, "weights_data");
>   u_multiplicities = s.attr(Ent::B_SPLINE_SURFACE_WITH_KNOTS, "u_multiplicities");
>   v_multiplicities = s.attr(Ent::B_SPLINE_SURFACE_WITH_KNOTS, "v_multiplicities");
>   u_knots = s.attr(Ent::B_SPLINE_SURFACE_WITH_KNOTS, "u_knots");
>   v_knots = s.attr(Ent::B_SPLINE_SURFACE_WITH_KNOTS, "v_knots");
>   swept_curve = s.attr(Ent::SWEPT_SURFACE, "swept_curve");
>   extrusion_axis = s.attr(Ent::SURFACE_OF_LINEAR_EXTRUSION, "extrusion_axis");
>   axis_position = s.attr(Ent::SURFACE_OF_REVOLUTION, "axis_position");
>   axis1 = s.attr(Ent::AXIS1_PLACEMENT, "axis");
>   trimmed_sense = s.attr(Ent::TRIMMED_CURVE, "sense_agreement");
>   surface_position = s.attr(Ent::ELEMENTARY_SURFACE, "position");
>   cylinder_radius = s.attr(Ent::CYLINDRICAL_SURFACE, "radius");
>   cone_radius = s.attr(Ent::CONICAL_SURFACE, "radius");
>   cone_semi_angle = s.attr(Ent::CONICAL_SURFACE, "semi_angle");
>   sphere_radius = s.attr(Ent::SPHERICAL_SURFACE, "radius");
>   major_radius = s.attr(Ent::TOROIDAL_SURFACE, "major_radius");
>   minor_radius = s.attr(Ent::TOROIDAL_SURFACE, "minor_radius");
>   vertex_geometry = s.attr(Ent::VERTEX_POINT, "vertex_geometry");
>   edge_start = s.attr(Ent::EDGE, "edge_start");
>   edge_end = s.attr(Ent::EDGE, "edge_end");
>   edge_geometry = s.attr(Ent::EDGE_CURVE, "edge_geometry");
>   edge_same_sense = s.attr(Ent::EDGE_CURVE, "same_sense");
>   edge_element = s.attr(Ent::ORIENTED_EDGE, "edge_element");
>   edge_orientation = s.attr(Ent::ORIENTED_EDGE, "orientation");
>   edge_list = s.attr(Ent::PATH, "edge_list");
>   loop_vertex = s.attr(Ent::VERTEX_LOOP, "loop_vertex");
>   bound = s.attr(Ent::FACE_BOUND, "bound");
>   bound_orientation = s.attr(Ent::FACE_BOUND, "orientation");
>   face_bounds = s.attr(Ent::FACE, "bounds");
>   face_geometry = s.attr(Ent::FACE_SURFACE, "face_geometry");
>   face_same_sense = s.attr(Ent::FACE_SURFACE, "same_sense");
>   cfs_faces = s.attr(Ent::CONNECTED_FACE_SET, "cfs_faces");
>   closed_shell_element = s.attr(Ent::ORIENTED_CLOSED_SHELL, "closed_shell_element");
>   shell_orientation = s.attr(Ent::ORIENTED_CLOSED_SHELL, "orientation");
>   outer = s.attr(Ent::MANIFOLD_SOLID_BREP, "outer");
>   voids = s.attr(Ent::BREP_WITH_VOIDS, "voids");
>   rep_name = s.attr(Ent::REPRESENTATION, "name");
>   rep_items = s.attr(Ent::REPRESENTATION, "items");
>   context_of_items = s.attr(Ent::REPRESENTATION, "context_of_items");
>   units = s.attr(Ent::GLOBAL_UNIT_ASSIGNED_CONTEXT, "units");
>   uncertainty = s.attr(Ent::GLOBAL_UNCERTAINTY_ASSIGNED_CONTEXT, "uncertainty");
>   dimensions = s.attr(Ent::NAMED_UNIT, "dimensions");
>   si_prefix = s.attr(Ent::SI_UNIT, "prefix");
>   si_name = s.attr(Ent::SI_UNIT, "name");
>   unit_name = s.attr(Ent::CONVERSION_BASED_UNIT, "name");
>   conversion_factor = s.attr(Ent::CONVERSION_BASED_UNIT, "conversion_factor");
>   value_component = s.attr(Ent::MEASURE_WITH_UNIT, "value_component");
>   unit_component = s.attr(Ent::MEASURE_WITH_UNIT, "unit_component");
>   mapping_origin = s.attr(Ent::REPRESENTATION_MAP, "mapping_origin");
>   mapped_representation = s.attr(Ent::REPRESENTATION_MAP, "mapped_representation");
>   mapping_source = s.attr(Ent::MAPPED_ITEM, "mapping_source");
>   mapping_target = s.attr(Ent::MAPPED_ITEM, "mapping_target");
>   rep_1 = s.attr(Ent::REPRESENTATION_RELATIONSHIP, "rep_1");
>   rep_2 = s.attr(Ent::REPRESENTATION_RELATIONSHIP, "rep_2");
>   transformation_operator =
>       s.attr(Ent::REPRESENTATION_RELATIONSHIP_WITH_TRANSFORMATION, "transformation_operator");
>   transform_item_1 = s.attr(Ent::ITEM_DEFINED_TRANSFORMATION, "transform_item_1");
>   transform_item_2 = s.attr(Ent::ITEM_DEFINED_TRANSFORMATION, "transform_item_2");
>   product_id = s.attr(Ent::PRODUCT, "id");
>   product_name = s.attr(Ent::PRODUCT, "name");
>   of_product = s.attr(Ent::PRODUCT_DEFINITION_FORMATION, "of_product");
>   formation = s.attr(Ent::PRODUCT_DEFINITION, "formation");
>   property_definition = s.attr(Ent::PROPERTY_DEFINITION, "definition");
>   representation_definition = s.attr(Ent::PROPERTY_DEFINITION_REPRESENTATION, "definition");
>   used_representation = s.attr(Ent::PROPERTY_DEFINITION_REPRESENTATION, "used_representation");
>   usage_id = s.attr(Ent::PRODUCT_DEFINITION_RELATIONSHIP, "id");
>   usage_name = s.attr(Ent::PRODUCT_DEFINITION_RELATIONSHIP, "name");
>   relating = s.attr(Ent::PRODUCT_DEFINITION_RELATIONSHIP, "relating_product_definition");
>   related = s.attr(Ent::PRODUCT_DEFINITION_RELATIONSHIP, "related_product_definition");
>   representation_relation =
>       s.attr(Ent::CONTEXT_DEPENDENT_SHAPE_REPRESENTATION, "representation_relation");
>   represented_product_relation =
>       s.attr(Ent::CONTEXT_DEPENDENT_SHAPE_REPRESENTATION, "represented_product_relation");
> }
>
> const Attrs& attrs() {
>   static const Attrs a;
>   return a;
> }
>
> Reader::Reader(const ExchangeFile& file, io::ImportResult& out, JobContext& job)
>     : file_(file),
>       out_(out),
>       diags_(out.diagnostics),
>       job_(job),
>       schema_(Schema::get()),
>       a_(attrs()) {
>   name_ent_.reserve(file.names.size());
>   for (const std::string& n : file.names) name_ent_.push_back(schema_.find(n));
>   const std::size_t n = file.instances.size();
>   principal_.assign(n, Ent::None);
>   for (std::size_t i = 0; i < n; ++i) {
>     std::size_t best = 0;
>     for (const Record& r : file.records_of(file.instances[i])) {
>       const Ent e = ent(r);
>       if (e != Ent::None && schema_.info(e).layout.size() > best) {
>         best = schema_.info(e).layout.size();
>         principal_[i] = e;
>       }
>     }
>   }
>   state_.assign(n, State::Unseen);
>   built_.assign(n, 0);
>   built_stamp_.assign(n, 0);
>   built_as_.assign(n, 0);
>   work_limit_ = file.values.size() + 1024;
> }
>
> bool Reader::is(Inst i, Ent e) const {
>   for (const Record& r : file_.records_of(file_.instances[i])) {
>     const Ent t = ent(r);
>     if (t != Ent::None && schema_.is_a(t, e)) return true;
>   }
>   return false;
> }
>
> const Value* Reader::get(Inst i, Attr a) const {
>   const Instance& in = file_.instances[i];
>   const auto records = file_.records_of(in);
>   if (!in.complex) {
>     if (records.empty()) return nullptr;
>     const Ent t = ent(records[0]);
>     if (t == Ent::None) return nullptr;
>     const int off = schema_.offset(t, a.owner);
>     if (off < 0) return nullptr;
>     const auto params = file_.params(records[0]);
>     const std::size_t pos = static_cast<std::size_t>(off) + a.index;
>     return pos < params.size() ? &params[pos] : nullptr;
>   }
>   for (const Record& r : records) {
>     if (ent(r) != a.owner) continue;
>     const auto params = file_.params(r);
>     return a.index < params.size() ? &params[a.index] : nullptr;
>   }
>   return nullptr;
> }
>
> Inst Reader::target(const Value* v) const {
>   if (v == nullptr || v->kind != ValueKind::Ref) return kNoInst;
>   const std::int64_t t = file_.target(*v);
>   return t < 0 ? kNoInst : static_cast<Inst>(t);
> }
>
> bool Reader::number(const Value* v, double& out) const {
>   // A measure may be written with its type: LENGTH_MEASURE(25.4).
>   for (int depth = 0; v != nullptr && v->kind == ValueKind::Typed && depth < 4; ++depth) {
>     v = &file_.inner(*v);
>   }
>   if (v == nullptr) return false;
>   if (v->kind == ValueKind::Real) {
>     out = v->real;
>     return true;
>   }
>   if (v->kind == ValueKind::Integer) {
>     out = static_cast<double>(v->integer);
>     return true;
>   }
>   return false;
> }
>
> bool Reader::flag(const Value* v, bool& out) const {
>   const std::string_view name = enum_text(v);
>   if (name == "T") {
>     out = true;
>     return true;
>   }
>   if (name == "F") {
>     out = false;
>     return true;
>   }
>   return false;
> }
>
> std::string_view Reader::text(const Value* v) const {
>   if (v == nullptr || v->kind != ValueKind::String) return {};
>   return file_.string(*v);
> }
>
> std::string_view Reader::enum_text(const Value* v) const {
>   if (v == nullptr || v->kind != ValueKind::Enum) return {};
>   return file_.enum_name(*v);
> }
>
> std::span<const Value> Reader::list(const Value* v) const {
>   if (v == nullptr) return {};
>   return file_.items(*v);
> }
>
> Role Reader::role(Inst i, std::string_view* label) const {
>   // For an instance with several type names the strongest statement wins: geometry that is not
>   // read before a name that is not known, that before "ignored", that before "read".
>   auto rank = [](Role r) {
>     switch (r) {
>       case Role::Deferred:
>         return 4;
>       case Role::Unsupported:
>         return 3;
>       case Role::Unknown:
>         return 2;
>       case Role::Ignored:
>         return 1;
>       default:
>         return 0;
>     }
>   };
>   Role best = Role::Known;
>   std::string_view best_label;
>   for (const Record& r : file_.records_of(file_.instances[i])) {
>     std::string_view l;
>     const Role here = schema_.classify(file_.type_name(r), &l);
>     if (rank(here) > rank(best)) {
>       best = here;
>       best_label = l;
>     }
>   }
>   if (label != nullptr) *label = best_label;
>   return best;
> }
>
> bool Reader::is_view(Inst i) const {
>   if (role(i) != Role::Ignored) return false;  // something in it is reported: not a plain view
>   for (const Record& r : file_.records_of(file_.instances[i])) {
>     std::string_view l;
>     if (schema_.classify(file_.type_name(r), &l) == Role::Ignored &&
>         (l == "annotation" || l == "presentation")) {
>       return true;
>     }
>   }
>   return false;
> }
>
> std::string Reader::type_text(Inst i) const {
>   const auto records = file_.records_of(file_.instances[i]);
>   if (records.size() == 1) return std::string(file_.type_name(records[0]));
>   std::vector<std::string_view> names;
>   for (const Record& r : records) names.push_back(file_.type_name(r));
>   std::sort(names.begin(), names.end());
>   std::string out;
>   for (std::string_view n : names) {
>     if (!out.empty()) out.push_back('+');
>     out += n;
>   }
>   return out;
> }
>
> std::string Reader::label(Inst i) const {
>   const Ent p = principal_[i];
>   const std::string name = p != Ent::None && file_.instances[i].complex
>                                ? std::string(schema_.info(p).name)
>                                : type_text(i);
>   return name + " #" + std::to_string(id(i));
> }
>
> SourceRef Reader::src(Inst i) const {
>   SourceRef s;
>   s.entity_id = id(i);
>   if (principal_[i] != Ent::None) s.entity_type = schema_.info(principal_[i]).name;
>   return s;
> }
>
> void Reader::diag(Severity s, std::string_view code, Inst i, std::string message,
>                   std::string effect) {
>   Diagnostic d;
>   d.severity = s;
>   d.code = std::string(code);
>   d.entity_id = id(i);
>   d.entity_type = type_text(i);
>   d.line = file_.instances[i].line;
>   d.message = std::move(message);
>   d.effect = std::move(effect);
>   diags_.add(std::move(d));
> }
>
> Inst Reader::follow(Inst from, Attr a, std::string_view effect) {
>   const Inst t = follow_optional(from, a, effect);
>   if (t == kNoInst) {
>     diag(Severity::Error, "step.invalid_instance", from,
>          label(from) + " has no reference where its " + std::string(schema_.attr_name(a)) +
>              " should be",
>          std::string(effect));
>     reported(from);
>   }
>   return t == kFailed ? kNoInst : t;
> }
>
> // kNoInst: the attribute is left out. kFailed: it is there and leads nowhere (reported).
> Inst Reader::follow_optional(Inst from, Attr a, std::string_view effect) {
>   const Value* v = get(from, a);
>   if (v == nullptr || v->kind != ValueKind::Ref) return kNoInst;
>   const Inst t = target(v);
>   if (t != kNoInst) return t;
>   diag(Severity::Error, "step.dangling_reference", from,
>        label(from) + ": its " + std::string(schema_.attr_name(a)) + " refers to #" +
>            std::to_string(v->ref) + ", which the file does not define or which could not be read",
>        std::string(effect));
>   reported(from);
>   return kFailed;
> }
>
> Inst Reader::follow_item(Inst from, Attr a, const Value& v, std::string_view effect) {
>   const Inst t = target(&v);
>   if (t != kNoInst) return t;
>   const std::string where = label(from) + ": its " + std::string(schema_.attr_name(a));
>   if (v.kind == ValueKind::Ref) {
>     diag(Severity::Error, "step.dangling_reference", from,
>          where + " refers to #" + std::to_string(v.ref) +
>              ", which the file does not define or which could not be read",
>          std::string(effect));
>   } else {
>     diag(Severity::Error, "step.invalid_instance", from,
>          where + " holds something that is not a reference", std::string(effect));
>   }
>   reported(from);
>   return kNoInst;
> }
>
> void Reader::unusable(Inst i, Attr a, Inst because, std::string_view effect) {
>   std::string what = "its " + std::string(schema_.attr_name(a));
>   if (because != kNoInst) what += ", " + label(because) + ",";
>   diag(Severity::Error, "step.unusable", i,
>        label(i) + " cannot be used: " + what + " could not be read", std::string(effect));
>   reported(i);
> }
>
> bool Reader::stopped() {
>   if (cancelled_ || limit_reported_) return true;
>   if (++work_ > work_limit_) {
>     limit_reported_ = true;
>     diags_.add(Severity::Error, "step.limit", {}, 0,
>                "the file asks for far more faces and edges than it contains: the same loops or "
>                "faces are referred to again and again",
>                "reading of solids stops here. What was read so far is kept");
>     return true;
>   }
>   if ((work_ & 0x3FF) == 0 && job_.cancelled()) cancelled_ = true;
>   return cancelled_;
> }
>
> void Reader::read_header() {
>   io::FileInfo& f = out_.file;
>   f.lines = file_.lines;
>   f.schemas = file_.header.schemas;
>   f.originating_system = file_.header.originating_system;
>   f.preprocessor = file_.header.preprocessor_version;
>   f.time_stamp = file_.header.time_stamp;
>   f.complete = file_.complete;
>   for (const std::string& schema : f.schemas) {
>     std::string upper;
>     for (char c : schema) upper.push_back(c >= 'a' && c <= 'z' ? static_cast<char>(c - 32) : c);
>     const auto has = [&](std::string_view s) { return upper.find(s) != std::string::npos; };
>     if (has("AP242")) {
>       f.application_protocol = "AP242";
>     } else if (has("AP214") || has("AUTOMOTIVE_DESIGN")) {
>       f.application_protocol = "AP214";
>     } else if (has("AP203") || has("CONFIG_CONTROL_DESIGN") ||
>                has("CONFIGURATION_CONTROL_3D_DESIGN")) {
>       f.application_protocol = "AP203";
>     }
>     if (!f.application_protocol.empty()) break;
>   }
>   if (f.application_protocol.empty() && !f.schemas.empty()) {
>     diags_.add(Severity::Warning, "step.unknown_schema", {}, 0,
>                "the file is written to the schema " + f.schemas[0] +
>                    ", which is not one this reader was made for (AP203, AP214, AP242)",
>                "it is read with what those have in common. Types of other schemas show up as "
>                "unknown");
>   }
> }
>
> void Reader::run() {
>   read_header();
>   if (!file_.is_step) return;
>   job_.report("reading solids", 0.5);
>   read_structure();
>   if (cancelled_) {
>     out_.cancelled = true;
>     return;
>   }
>   job_.report("checking solids", 0.85);
>   for (io::Part& part : out_.parts) {
>     part.check = brep::check(part.model, part.stated_tolerance, diags_);
>   }
>   job_.report("accounting for every instance", 0.95);
>   account();
>   job_.report("done", 1.0);
> }
>
> // Gives every instance that is still unseen its final state, reports what was not converted,
> // and writes the census.
> void Reader::account() {
>   const Inst n = static_cast<Inst>(file_.instances.size());
>   std::vector<Inst> stack;
>   const auto spread = [&](State to) {
>     while (!stack.empty()) {
>       const Inst i = stack.back();
>       stack.pop_back();
>       for_each_ref(i, [&](Inst t) {
>         if (state_[t] == State::Unseen) {
>           state_[t] = to;
>           stack.push_back(t);
>         }
>       });
>     }
>   };
>
>   // 1. What only reported instances refer to shares their fate.
>   for (Inst i = 0; i < n; ++i) {
>     if (state_[i] == State::Reported) stack.push_back(i);
>   }
>   spread(State::Reported);
>
>   // 2. Annotation, and the geometry that only annotation refers to, is ignored by design.
>   for (Inst i = 0; i < n; ++i) {
>     if (state_[i] != State::Unseen) continue;
>     std::string_view l;
>     if (role(i, &l) == Role::Ignored && l == "annotation") {
>       state_[i] = State::Ignored;
>       stack.push_back(i);
>     }
>   }
>   spread(State::Ignored);
>
>   // 3. Geometry the reader does not convert and types it does not know, where nothing that was
>   // read led to them: one diagnostic per type, for the instances nothing else of this kind
>   // refers to. What hangs below them shares their fate.
>   std::vector<Inst> open;
>   for (Inst i = 0; i < n; ++i) {
>     if (state_[i] != State::Unseen) continue;
>     const Role r = role(i);
>     if (r == Role::Deferred || r == Role::Unsupported || r == Role::Unknown) open.push_back(i);
>   }
>   std::vector<std::uint8_t> covered(n, 0);
>   std::vector<std::uint8_t> expanded(n, 0);
>   for (Inst u : open) {
>     if (expanded[u]) continue;
>     expanded[u] = 1;
>     stack.push_back(u);
>     while (!stack.empty()) {
>       const Inst i = stack.back();
>       stack.pop_back();
>       for_each_ref(i, [&](Inst t) {
>         if (state_[t] != State::Unseen) return;
>         covered[t] = 1;
>         if (!expanded[t]) {
>           expanded[t] = 1;
>           stack.push_back(t);
>         }
>       });
>     }
>   }
>   bool any_top = false;
>   for (Inst u : open) any_top = any_top || !covered[u];
>   struct Summary {
>     std::uint64_t count = 0;
>     Inst first = kNoInst;
>   };
>   std::map<std::string, Summary> summaries;
>   for (Inst u : open) {
>     if (covered[u] && any_top) continue;
>     Summary& s = summaries[type_text(u)];
>     if (s.count++ == 0) s.first = u;
>   }
>   for (const auto& [type, s] : summaries) {
>     std::string_view l;
>     const Role r = role(s.first, &l);
>     const std::string many = std::to_string(s.count) + " instance(s) of " + type;
>     const std::string where =
>         ", the first on line " + std::to_string(file_.instances[s.first].line);
>     if (r == Role::Unknown) {
>       diag(Severity::Info, "step.unknown_type", s.first,
>            many + ", a type this reader does not know" + where,
>            "they are not read. Nothing that was read refers to them");
>     } else if (r == Role::Unsupported) {
>       diag(Severity::Warning, "step.unsupported_content", s.first,
>            many + " (" + std::string(l) + ")" + where, "they are not converted");
>     } else {
>       diag(Severity::Info, "step.deferred_content", s.first,
>            many + " (" + std::string(l) + ") that no solid uses" + where, "they are not read");
>     }
>   }
>   for (Inst u : open) state_[u] = State::Reported;
>   for (Inst i = 0; i < n; ++i) {
>     if (covered[i] && state_[i] == State::Unseen) state_[i] = State::Reported;
>   }
>
>   // 4. The rest is ignored: types that are ignored by design, and instances of types the reader
>   // reads that are not part of any solid, placement, unit or product it read.
>   struct Count {
>     std::uint64_t n = 0, used = 0, ignored = 0, reported = 0;
>   };
>   std::vector<Count> simple(file_.names.size());
>   std::map<std::string, std::pair<Count, Inst>> complex;
>   for (Inst i = 0; i < n; ++i) {
>     if (state_[i] == State::Unseen) state_[i] = State::Ignored;
>     const Instance& in = file_.instances[i];
>     const auto records = file_.records_of(in);
>     Count* c = nullptr;
>     if (records.size() == 1) {
>       c = &simple[records[0].type];
>     } else {
>       auto& entry = complex[type_text(i)];
>       if (entry.first.n == 0) entry.second = i;
>       c = &entry.first;
>     }
>     ++c->n;
>     if (state_[i] == State::Used) {
>       ++c->used;
>       ++out_.accounting.used;
>     } else if (state_[i] == State::Ignored) {
>       ++c->ignored;
>       ++out_.accounting.ignored;
>     } else {
>       ++c->reported;
>       ++out_.accounting.reported;
>     }
>   }
>   out_.accounting.instances = n;
>   const auto treatment = [](Role r) {
>     switch (r) {
>       case Role::Known:
>         return io::Treatment::Read;
>       case Role::Ignored:
>         return io::Treatment::Ignored;
>       case Role::Deferred:
>         return io::Treatment::Deferred;
>       case Role::Unsupported:
>         return io::Treatment::Unsupported;
>       default:
>         return io::Treatment::Unknown;
>     }
>   };
>   const auto entry = [&](std::string type, Role r, std::string_view kind, const Count& c) {
>     io::CensusEntry e;
>     e.type = std::move(type);
>     e.treatment = treatment(r);
>     e.kind = std::string(kind);
>     e.count = c.n;
>     e.used = c.used;
>     e.ignored = c.ignored;
>     e.reported = c.reported;
>     out_.census.push_back(std::move(e));
>   };
>   for (std::size_t k = 0; k < simple.size(); ++k) {
>     if (simple[k].n == 0) continue;
>     std::string_view kind;
>     const Role r = schema_.classify(file_.names[k], &kind);
>     entry(file_.names[k], r, kind, simple[k]);
>   }
>   for (const auto& [type, value] : complex) {
>     std::string_view kind;
>     const Role r = role(value.second, &kind);
>     entry(type, r, kind, value.first);
>   }
>   std::sort(out_.census.begin(), out_.census.end(),
>             [](const io::CensusEntry& a, const io::CensusEntry& b) { return a.type < b.type; });
> }
>
> // --- the importer ------------------------------------------------------------------------------
>
> io::ImportResult read(std::string_view bytes, std::string_view name, JobContext& job) {
>   io::ImportResult out;
>   out.file.name = std::string(io::base_name(name));
>   out.file.format = "STEP";
>   out.file.bytes = bytes.size();
>   const ExchangeFile file = parse_exchange_file(bytes, out.diagnostics, job);
>   if (file.cancelled) {
>     out.cancelled = true;
>     return out;
>   }
>   Reader reader(file, out, job);
>   reader.run();
>   return out;
> }
>
> namespace {
>
> class StepImporter final : public io::Importer {
>  public:
>   io::ImporterInfo info() const override { return {"STEP", {"stp", "step", "p21"}, "1"}; }
>
>   io::Probe probe(io::ByteSource& source) const override {
>     char head[64];
>     const std::size_t n = source.read_at(0, head);
>     std::string_view text(head, n);
>     if (text.starts_with("\xEF\xBB\xBF")) text.remove_prefix(3);
>     while (!text.empty() && static_cast<unsigned char>(text.front()) <= ' ') text.remove_prefix(1);
>     io::Probe p;
>     p.recognized = text.starts_with("ISO-10303-21");
>     if (p.recognized) p.detail = "an ISO 10303-21 exchange file";
>     return p;
>   }
>
>   io::ImportResult import(io::ByteSource& source, const io::ImportOptions& options,
>                           JobContext& job) const override {
>     std::string bytes;
>     if (source.size() > options.max_bytes || !io::read_all(source, options.max_bytes, bytes)) {
>       io::ImportResult out;
>       out.file.name = std::string(io::base_name(source.name()));
>       out.file.format = "STEP";
>       out.file.bytes = source.size();
>       const bool large = source.size() > options.max_bytes;
>       out.diagnostics.add(Severity::Error, large ? "io.too_large" : "io.read_failed", {}, 0,
>                           large ? "the file is larger than the limit of " +
>                                       std::to_string(options.max_bytes) + " bytes"
>                                 : "the file could not be read to its end",
>                           "nothing was read");
>       return out;
>     }
>     return read(bytes, source.name(), job);
>   }
> };
>
> }  // namespace
>
> std::unique_ptr<io::Importer> make_importer() { return std::make_unique<StepImporter>(); }
>
> }  // namespace fg::step
> ```
<!-- context:end -->

## Connections
- [[dot-account()]] - `contains` [EXTRACTED]
- [[dot-read_header()]] - `contains` [EXTRACTED]
- [[dot-run()_2]] - `contains` [EXTRACTED]
- [[dot-stopped()]] - `contains` [EXTRACTED]
- [[AttrsAttrs()]] - `contains` [EXTRACTED]
- [[Module step (fgstep, P1) ISO 10303-21 parser, entity mapping, units, assembly tree]] - `implements` [INFERRED]
- [[One static library, fieldgeom, with sources grouped by module; the layering test, not separate targets, checks which module may include which]] - `references` [EXTRACTED]
- [[ReaderReader()]] - `contains` [EXTRACTED]
- [[Readerdiag()]] - `contains` [EXTRACTED]
- [[Readerenum_text()]] - `contains` [EXTRACTED]
- [[Readerflag()]] - `contains` [EXTRACTED]
- [[Readerfollow()]] - `contains` [EXTRACTED]
- [[Readerfollow_item()]] - `contains` [EXTRACTED]
- [[Readerfollow_optional()]] - `contains` [EXTRACTED]
- [[Readerget()]] - `contains` [EXTRACTED]
- [[Readeris()]] - `contains` [EXTRACTED]
- [[Readeris_view()]] - `contains` [EXTRACTED]
- [[Readerlabel()]] - `contains` [EXTRACTED]
- [[Readerlist()]] - `contains` [EXTRACTED]
- [[Readernumber()]] - `contains` [EXTRACTED]
- [[Readerrole()]] - `contains` [EXTRACTED]
- [[Readersrc()]] - `contains` [EXTRACTED]
- [[Readertarget()]] - `contains` [EXTRACTED]
- [[Readertext()]] - `contains` [EXTRACTED]
- [[Readertype_text()]] - `contains` [EXTRACTED]
- [[Readerunusable()]] - `contains` [EXTRACTED]
- [[StepImporter]] - `contains` [EXTRACTED]
- [[What exists after P1 the reader, fg inspect, fg view, the engine facade]] - `references` [INFERRED]
- [[algorithm]] - `imports` [EXTRACTED]
- [[attrs()]] - `contains` [EXTRACTED]
- [[brepcheck.h]] - `imports` [EXTRACTED]
- [[check_7]] - `imports` [EXTRACTED]
- [[make_importer()]] - `contains` [EXTRACTED]
- [[map_21]] - `imports` [EXTRACTED]
- [[read()_5]] - `contains` [EXTRACTED]
- [[reader.h]] - `imports` [EXTRACTED]
- [[reader_impl.h]] - `imports` [EXTRACTED]
- [[source.h]] - `imports` [EXTRACTED]
- [[utility]] - `imports` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_239
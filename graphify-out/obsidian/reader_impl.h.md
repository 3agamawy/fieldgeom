---
source_file: "src/step/reader_impl.h"
type: "code"
community: "Community 185"
location: "L1"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_185
---

# reader_impl.h

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

File [src/step/reader_impl.h](vscode://file/C:/Users/3agamawy/fieldgeom/src/step/reader_impl.h) · 296 lines

Recent commits:

- 2026-12-08 · `596a825f1` · Freeform faces: B-spline surfaces and surfaces of revolution and extrusion get exact-bound distances
- 2026-12-06 · `4be2b1e89` · step, brep: read hyperbolas and parabolas, read B-spline edge curves as known geometry
- 2026-12-05 · `83f8c787e` · step reader: a B-spline surface keeps the box of its control points
- 2026-12-03 · `936aa5bdc` · P1: exact boxes along arcs, saved views are not placements, census kinds
- 2026-12-03 · `2e072c142` · P1: B-spline edge curves read as data, edges as polylines, extents
- 2026-12-03 · `02b021fff` · P1: 10,000 corrupted copies through the whole reader, and the crash they found
- 2026-12-03 · `db82070d0` · P1 (in progress): STEP reader, B-rep checks and importer interface

Opening comment:

```cpp
// Sign convention: NEGATIVE inside (union = min). Units: millimetres.
//
// The STEP reader behind fg::step::read(): from the instance table of an exchange file to parts,
// an assembly structure, a census and diagnostics. Internal to the step module.
//
// How faults are reported. The instance at which a fault is found reports it (a reference to
// nothing, a radius of zero, a type that cannot stand where it stands). Every instance that
// cannot be used because of another one reports "step.unusable" and names that other one, at
// these levels only: vertex, edge, curve, surface, shell, solid, placement. A face that loses
// part of its boundary reports "step.incomplete_face". Nothing is dropped without one of these.
```

> [!abstract]- Full source (296 lines)
> ```cpp
> // Sign convention: NEGATIVE inside (union = min). Units: millimetres.
> //
> // The STEP reader behind fg::step::read(): from the instance table of an exchange file to parts,
> // an assembly structure, a census and diagnostics. Internal to the step module.
> //
> // How faults are reported. The instance at which a fault is found reports it (a reference to
> // nothing, a radius of zero, a type that cannot stand where it stands). Every instance that
> // cannot be used because of another one reports "step.unusable" and names that other one, at
> // these levels only: vertex, edge, curve, surface, shell, solid, placement. A face that loses
> // part of its boundary reports "step.incomplete_face". Nothing is dropped without one of these.
> #pragma once
>
> #include <cstdint>
> #include <span>
> #include <string>
> #include <string_view>
> #include <unordered_map>
> #include <unordered_set>
> #include <vector>
>
> #include "fieldgeom/brep/model.h"
> #include "fieldgeom/core/diagnostic.h"
> #include "fieldgeom/core/job.h"
> #include "fieldgeom/core/vec.h"
> #include "fieldgeom/io/importer.h"
> #include "fieldgeom/step/part21.h"
> #include "schema.h"
>
> namespace fg::step {
>
> using Inst = std::uint32_t;  // index into ExchangeFile::instances
> inline constexpr Inst kNoInst = 0xFFFFFFFFu;
> inline constexpr std::uint32_t kFailed = 0xFFFFFFFEu;  // tried before, could not be read
>
> // The attributes the reader uses, looked up once by name in the entity table.
> struct Attrs {
>   Attr item_name, coordinates, direction_ratios, vector_orientation, location, axis, ref_direction;
>   Attr line_pnt, line_dir, conic_position, circle_radius, semi_axis_1, semi_axis_2;
>   Attr semi_axis, semi_imag_axis, focal_dist;
>   Attr basis_curve, curve_3d;
>   Attr spline_degree, control_points_list, knot_multiplicities, spline_knots, weights_data;
>   Attr surface_u_degree, surface_v_degree, surface_points, surface_weights;
>   Attr u_multiplicities, v_multiplicities, u_knots, v_knots;
>   Attr swept_curve, extrusion_axis, axis_position, axis1, trimmed_sense;
>   Attr surface_position, cylinder_radius, cone_radius, cone_semi_angle, sphere_radius;
>   Attr major_radius, minor_radius;
>   Attr vertex_geometry, edge_start, edge_end, edge_geometry, edge_same_sense;
>   Attr edge_element, edge_orientation, edge_list, loop_vertex, bound, bound_orientation;
>   Attr face_bounds, face_geometry, face_same_sense;
>   Attr cfs_faces, closed_shell_element, shell_orientation, outer, voids;
>   Attr rep_name, rep_items, context_of_items, units, uncertainty;
>   Attr dimensions, si_prefix, si_name, unit_name, conversion_factor;
>   Attr value_component, unit_component;
>   Attr mapping_origin, mapped_representation, mapping_source, mapping_target;
>   Attr rep_1, rep_2, transformation_operator, transform_item_1, transform_item_2;
>   Attr product_id, product_name, of_product, formation;
>   Attr property_definition, representation_definition, used_representation;
>   Attr usage_id, usage_name, relating, related;
>   Attr representation_relation, represented_product_relation;
>   Attrs();
> };
> const Attrs& attrs();
>
> class Reader {
>  public:
>   Reader(const ExchangeFile& file, io::ImportResult& out, JobContext& job);
>   void run();
>
>  private:
>   enum class State : std::uint8_t { Unseen, Used, Reported, Ignored };
>
>   struct Context {
>     io::Units units;
>     double stated = -1.0;  // the stated uncertainty in millimetres. Negative: none
>   };
>
>   static constexpr std::uint32_t kNoGroup = 0xFFFFFFFFu;
>
>   struct RepInfo {
>     Inst inst = kNoInst;
>     std::uint32_t group = 0;
>     Inst usage = kNoInst;  // the usage of a product whose placement this representation carries
>     std::vector<Inst> solids;
>     std::vector<Inst> mapped;
>   };
>   // Representations that describe one shape: joined by relationships without a transformation,
>   // or by being the shape of one product definition.
>   struct Group {
>     std::vector<std::uint32_t> reps;  // indices into reps_, in file order
>     std::vector<Inst> products;       // the product definitions whose shape this is
>     std::int32_t part = -1;
>     std::int32_t component = -1;  // of its first product, or the one made for it
>     bool usage_only = true;       // every representation in it only carries a usage's placement
>   };
>   // A mapped item: one representation placed inside another.
>   struct Mapped {
>     Inst item = kNoInst;
>     Inst rep = kNoInst;         // the first representation that lists it
>     Inst map = kNoInst;         // its REPRESENTATION_MAP
>     Inst mapped_rep = kNoInst;  // the representation it places
>     Inst origin = kNoInst;
>     std::uint32_t parent_group = kNoGroup;
>     std::uint32_t child_group = kNoGroup;
>     bool done = false;
>   };
>   struct Usage {
>     std::uint32_t parent = 0;  // components
>     std::uint32_t child = 0;
>     bool valid = false;
>     bool placed = false;
>   };
>
>   // --- instances and values (reader.cpp) -------------------------------------------------------
>   std::uint64_t id(Inst i) const { return file_.instances[i].id; }
>   Ent ent(const Record& r) const { return name_ent_[r.type]; }
>   Ent principal(Inst i) const { return principal_[i]; }
>   bool is(Inst i, Ent e) const;
>   const Value* get(Inst i, Attr a) const;
>   Inst target(const Value* v) const;
>   bool number(const Value* v, double& out) const;
>   bool flag(const Value* v, bool& out) const;
>   std::string_view text(const Value* v) const;
>   std::string_view enum_text(const Value* v) const;
>   std::span<const Value> list(const Value* v) const;
>   Role role(Inst i, std::string_view* label = nullptr) const;
>   // A drawing, a saved view or a set of annotations: it shows shapes and is none itself.
>   bool is_view(Inst i) const;
>
>   std::string type_text(Inst i) const;  // "ADVANCED_FACE", or "A+B+C" for several type names
>   std::string label(Inst i) const;      // "ADVANCED_FACE #12"
>   SourceRef src(Inst i) const;          // for the model: id and a type name in static storage
>   void diag(Severity s, std::string_view code, Inst i, std::string message, std::string effect);
>   void use(Inst i) {
>     if (state_[i] == State::Unseen) state_[i] = State::Used;
>   }
>   void reported(Inst i) { state_[i] = State::Reported; }
>
>   // Follows the reference in attribute `a` of `from`. When there is none it reports why and
>   // returns kNoInst.
>   Inst follow(Inst from, Attr a, std::string_view effect);
>   // The same for an attribute that may be left out: no report then.
>   Inst follow_optional(Inst from, Attr a, std::string_view effect);
>   // The same for one element of a list attribute.
>   Inst follow_item(Inst from, Attr a, const Value& v, std::string_view effect);
>   void unusable(Inst i, Attr a, Inst because, std::string_view effect);
>   // Calls fn(target) for every reference the instance holds.
>   template <typename Fn>
>   void for_each_ref(Inst i, Fn&& fn) const;
>   bool stopped();
>
>   // --- units (reader_units.cpp) ----------------------------------------------------------------
>   const Context& context_of(Inst representation);
>   bool unit_factor(Inst unit, bool length, double& factor, std::string& name, int depth);
>
>   // --- geometry (reader_geometry.cpp) ----------------------------------------------------------
>   bool point3(Inst p, const Context& c, Vec3& out);
>   bool direction3(Inst d, Vec3& out);
>   bool frame(Inst placement, const Context& c, Frame3& out);
>   std::uint32_t curve(Inst edge);  // the curve of an edge: always an index into model.curves
>   // The same for a curve instance. `owner`: whose curve it is, in words.
>   std::uint32_t curve_at(Inst c, const std::string& owner);
>   std::uint32_t surface(Inst face);  // the surface of a face: always an index into model.surfaces
>   // The data of a B-spline curve: an index into model.splines, or brep::kNoIndex after
>   // reporting why they cannot be used.
>   std::uint32_t spline(Inst curve);
>   // The knots of a B-spline curve or of a surface in one of its two directions, for `count`
>   // control points. False after reporting why they cannot be used.
>   bool knots_of(Inst i, Attr multiplicities, Attr knots, std::size_t count, std::int64_t degree,
>                 std::string_view effect, std::vector<double>& out);
>   // The control points and weights of a B-spline surface, and the box that holds the surface.
>   // False after reporting why there is none.
>   bool surface_box(Inst surface, std::string_view face_text, brep::BSplineSurface& data, Box3& out);
>   // The curve and the axis of a surface of revolution or of extrusion. False after reporting.
>   bool swept(Inst surface, std::string_view face_text, brep::Surface& out);
>   std::uint32_t placeholder_curve(brep::CurveKind kind, Inst source);
>   std::uint32_t placeholder_surface(brep::SurfaceKind kind, Inst source);
>
>   // --- topology (reader_topology.cpp) ----------------------------------------------------------
>   std::uint32_t vertex(Inst v);  // an index into model.vertices, or kFailed
>   std::uint32_t edge(Inst e);    // an index into model.edges, or kFailed
>   void set_range(brep::Edge& e, Inst inst);
>   bool bound(Inst b, Inst face_inst, bool flip, brep::Face& face, std::uint32_t& lost);
>   void face(Inst f, bool flip, brep::Shell& shell);
>   void missing_face(brep::Shell& shell);
>   bool shell(Inst s, bool is_void, brep::Solid& solid);
>   void solid(Inst s);
>
>   // --- products, representations, assemblies (reader_assembly.cpp) -----------------------------
>   void read_structure();
>   void scan_items(RepInfo& rep);
>   void build_part(std::uint32_t group);
>   std::int32_t loose_solids(const std::vector<Inst>& solids);
>   std::uint32_t component_for_product(Inst pd);
>   std::uint32_t component_for_group(std::uint32_t group);
>   void adopt(std::uint32_t component, std::uint32_t group);
>   std::string product_name(Inst pd);
>   void resolve_usage(Inst usage);
>   void resolve_mapped(Inst item, const RepInfo& rep);
>   void not_a_representation(Inst i, std::string_view effect);
>   enum class Placement : std::uint8_t { Ok, Unsupported, Failed };  // the last two: reported
>   Placement placement_frame(Inst item, const Context& c, Frame3& out);
>   bool placement_from_relationship(Inst rr, std::uint32_t child_group, std::uint32_t parent_group,
>                                    Transform& t, std::uint32_t& child_rep_group);
>   bool placement_from_mapped_item(const Mapped& m, Transform& t);
>   bool rep_has_item(Inst rep, Inst item);
>   void add_occurrence(std::uint32_t parent, std::uint32_t child, const Transform& t,
>                       std::string name, Inst source);
>   void remove_cycles();
>
>   // --- accounting (reader.cpp) -----------------------------------------------------------------
>   void account();
>   void read_header();
>
>   const ExchangeFile& file_;
>   io::ImportResult& out_;
>   Diagnostics& diags_;
>   JobContext& job_;
>   const Schema& schema_;
>   const Attrs& a_;
>
>   std::vector<Ent> name_ent_;   // per name of the file: its entity, or Ent::None
>   std::vector<Ent> principal_;  // per instance: its most specific known type
>   std::vector<State> state_;    // per instance
>
>   std::unordered_map<Inst, Context> contexts_;
>   Context no_context_;
>   std::unordered_set<Inst> without_context_;  // representations already reported as such
>
>   // The part being built, and what was built for it already: per instance an index into the
>   // model. `built_stamp_` says whether the entry belongs to the part and context in hand.
>   io::Part* part_ = nullptr;
>   const Context* ctx_ = nullptr;
>   std::vector<std::uint32_t> built_;
>   std::vector<std::uint32_t> built_stamp_;
>   // What the entry was built as: 'v'ertex, 'e'dge, 'c'urve or 's'urface. A damaged file can use
>   // one instance in two of these places, and an index into one list must never serve another.
>   std::vector<char> built_as_;
>   bool built(Inst i, char as, std::uint32_t& index) const {
>     if (built_stamp_[i] != stamp_ || built_as_[i] != as) return false;
>     index = built_[i];
>     return true;
>   }
>   void remember(Inst i, char as, std::uint32_t index) {
>     built_[i] = index;
>     built_stamp_[i] = stamp_;
>     built_as_[i] = as;
>   }
>   std::uint32_t stamp_ = 0;
>
>   std::vector<RepInfo> reps_;
>   std::unordered_map<Inst, std::uint32_t> rep_index_;
>   std::vector<Group> groups_;
>   std::unordered_map<Inst, std::uint32_t> group_of_product_;
>   std::unordered_map<Inst, std::uint32_t> component_of_product_;
>   std::vector<std::uint32_t> component_group_;  // per component: its group, or kNoGroup
>   std::unordered_map<Inst, std::unordered_set<Inst>> rep_items_;
>   std::unordered_set<Inst> solids_read_;
>   std::vector<Mapped> mapped_;
>   std::unordered_map<Inst, std::uint32_t> mapped_index_;
>   std::unordered_map<Inst, Inst> usage_of_mapped_;  // mapped item -> the usage it places
>   std::unordered_map<Inst, Usage> usages_;
>
>   // A file can refer to one loop from a million faces. The work done for topology is limited to
>   // what an honest file of the same size could ask for.
>   std::uint64_t work_ = 0;
>   std::uint64_t work_limit_ = 0;
>   bool limit_reported_ = false;
>   bool cancelled_ = false;
> };
>
> template <typename Fn>
> void Reader::for_each_ref(Inst i, Fn&& fn) const {
>   // Lists nest at most as deep as the parser allows, so this stack stays small. It allocates
>   // only for instances that hold lists.
>   std::vector<std::span<const Value>> stack;
>   for (const Record& r : file_.records_of(file_.instances[i])) {
>     std::span<const Value> values = file_.params(r);
>     for (;;) {
>       for (const Value& v : values) {
>         if (v.kind == ValueKind::Ref) {
>           const std::int64_t t = file_.target(v);
>           if (t >= 0) fn(static_cast<Inst>(t));
>         } else if (v.kind == ValueKind::List) {
>           stack.push_back(file_.items(v));
>         } else if (v.kind == ValueKind::Typed) {
>           stack.push_back(std::span<const Value>(&file_.inner(v), 1));
>         }
>       }
>       if (stack.empty()) break;
>       values = stack.back();
>       stack.pop_back();
>     }
>   }
> }
>
> }  // namespace fg::step
> ```
<!-- context:end -->

## Connections
- [[dot-for_each_ref()]] - `contains` [EXTRACTED]
- [[Attrs]] - `contains` [EXTRACTED]
- [[Inst_1]] - `contains` [EXTRACTED]
- [[Model_20]] - `imports` [EXTRACTED]
- [[Reader]] - `contains` [EXTRACTED]
- [[brepmodel.h]] - `imports` [EXTRACTED]
- [[cstdint]] - `imports` [EXTRACTED]
- [[diagnostic.h]] - `imports` [EXTRACTED]
- [[importer.h]] - `imports` [EXTRACTED]
- [[job.h]] - `imports` [EXTRACTED]
- [[part21.h]] - `imports` [EXTRACTED]
- [[reader.cpp]] - `imports` [EXTRACTED]
- [[reader_assembly.cpp]] - `imports` [EXTRACTED]
- [[reader_geometry.cpp]] - `imports` [EXTRACTED]
- [[reader_topology.cpp]] - `imports` [EXTRACTED]
- [[reader_units.cpp]] - `imports` [EXTRACTED]
- [[schema.h]] - `imports` [EXTRACTED]
- [[span_45]] - `imports` [EXTRACTED]
- [[string_141]] - `imports` [EXTRACTED]
- [[string_view_44]] - `imports` [EXTRACTED]
- [[unordered_map_8]] - `imports` [EXTRACTED]
- [[unordered_set_1]] - `imports` [EXTRACTED]
- [[vec.h]] - `imports` [EXTRACTED]
- [[vector_155]] - `imports` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_185
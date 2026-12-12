---
source_file: "include/fieldgeom/graph/feature.h"
type: "code"
community: "Community 185"
location: "L1"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_185
---

# feature.h

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

File [include/fieldgeom/graph/feature.h](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/graph/feature.h) · 182 lines

Recent commits:

- 2026-12-05 · `b303582da` · feature layer: features over the graph, edits as commands, a state for every feature

Opening comment:

```cpp
// Sign convention: NEGATIVE inside (union = min). Units: millimetres.
//
// The feature layer: records beside the field graph that say what a piece of geometry is
// (docs/specs/P2.md, section 9). A feature points at nodes of the graph and at faces of leaves.
// It holds no geometry of its own and there is no B-rep behind it: the shape is the graph, and a
// feature is a name for a part of it.
//
// Declaring, not designing: a feature is declared on nodes and faces that exist. Whether what it
// names is still there after an edit is not stored here. It is worked out from the graph and the
// field each time it is asked for (fieldgeom/feature/check.h).
```

> [!abstract]- Full source (182 lines)
> ```cpp
> // Sign convention: NEGATIVE inside (union = min). Units: millimetres.
> //
> // The feature layer: records beside the field graph that say what a piece of geometry is
> // (docs/specs/P2.md, section 9). A feature points at nodes of the graph and at faces of leaves.
> // It holds no geometry of its own and there is no B-rep behind it: the shape is the graph, and a
> // feature is a name for a part of it.
> //
> // Declaring, not designing: a feature is declared on nodes and faces that exist. Whether what it
> // names is still there after an edit is not stored here. It is worked out from the graph and the
> // field each time it is asked for (fieldgeom/feature/check.h).
> #pragma once
>
> #include <compare>
> #include <cstdint>
> #include <span>
> #include <string>
> #include <string_view>
> #include <vector>
>
> #include "fieldgeom/core/diagnostic.h"
> #include "fieldgeom/graph/graph.h"
>
> namespace fg::graph {
>
> // Ids are given out once, in increasing order, and never reused, as for nodes.
> struct FeatureId {
>   std::uint64_t v = 0;
>   friend constexpr auto operator<=>(const FeatureId&, const FeatureId&) = default;
> };
> struct DatumId {
>   std::uint64_t v = 0;
>   friend constexpr auto operator<=>(const DatumId&, const DatumId&) = default;
> };
>
> // One surface of the shape: a face of a leaf node. For a primitive the face is its number in
> // fieldgeom/prim/primitive.h (a cylinder: 0 side, 1 bottom, 2 top). For an imported solid it is
> // the index of the face in the part's model. This is what an evaluation reports as PatchId.
> struct FaceOrigin {
>   NodeId node;
>   std::uint32_t face = 0;
>   friend constexpr auto operator<=>(const FaceOrigin&, const FaceOrigin&) = default;
> };
>
> // A face name, stored as data: the feature it belongs to holds it, the role says what the face
> // is to the feature ("wall", "floor"), the number tells faces of one role apart (from 1), and
> // the origin is where the face comes from now. When a feature is rebuilt its names are kept and
> // their origins change, so whatever refers to "the wall of H1" still finds it.
> struct FaceName {
>   std::string role;
>   std::uint32_t number = 1;
>   FaceOrigin origin;
>   friend bool operator==(const FaceName&, const FaceName&) = default;
> };
>
> // A reference to a named face of a feature. Number 0 means every face of that role.
> struct FaceRef {
>   FeatureId feature;
>   std::string role;
>   std::uint32_t number = 1;
>   friend bool operator==(const FaceRef&, const FaceRef&) = default;
> };
>
> enum class RelationKind : std::uint8_t { Owns, DependsOn, AdjacentTo, PatternOf };
> std::string_view relation_name(RelationKind);
> struct Relation {
>   RelationKind kind = RelationKind::DependsOn;
>   FeatureId to;
>   friend bool operator==(const Relation&, const Relation&) = default;
> };
>
> struct Feature {
>   FeatureId id;
>   std::string name;             // for people: "H1"
>   std::string kind;             // a kind of the catalogue below: "hole"
>   std::vector<NodeId> makers;   // the nodes it owns: what makes its geometry
>   std::vector<FaceName> faces;  // its named faces
>   std::vector<FaceRef> inputs;  // the faces of other features it was placed on
>   std::vector<Relation> relations;
>   std::string note;  // the intent, in words
>   bool suppressed = false;
>   friend bool operator==(const Feature&, const Feature&) = default;
> };
>
> // Reference geometry: a named point, axis, plane or coordinate system. The numbers are in world
> // millimetres, and each may be a parameter:
> //   point  x, y, z
> //   axis   a point on it, then its direction
> //   plane  a point on it, then its normal
> //   frame  the origin, then the x, y and z axes (as a Transform node takes them)
> enum class DatumKind : std::uint8_t { Point, Axis, Plane, Frame };
> std::string_view datum_name(DatumKind);
> int datum_arg_count(DatumKind);
> struct Datum {
>   DatumId id;
>   std::string name;
>   DatumKind kind = DatumKind::Point;
>   std::vector<Scalar> args;
>   friend bool operator==(const Datum&, const Datum&) = default;
> };
>
> // The features and datums of one shape, each list by increasing id.
> struct Features {
>   std::vector<Feature> list;
>   std::vector<Datum> datums;
>   std::uint64_t next_feature = 1;
>   std::uint64_t next_datum = 1;
>
>   const Feature* find(FeatureId id) const;
>   const Datum* find_datum(DatumId id) const;
>   bool empty() const { return list.empty() && datums.empty(); }
>   friend bool operator==(const Features&, const Features&) = default;
> };
>
> // ------------------------------------------------------------------------------- the catalogue
> // How a named face must show on the finished part for the feature to be what it says it is:
> //   Some  somewhere                 a floor, a flat wall, a chamfer
> //   Ring  all the way round its axis  the wall of a hole, a turned shoulder
> //   None  nowhere                   the two ends of the tool of a through hole: openings
> enum class Expect : std::uint8_t { Some, Ring, None };
> std::string_view expect_name(Expect);
>
> struct RoleRule {
>   std::string_view role;
>   Expect expect;
>   bool required;  // a feature of the kind that names no such face cannot be checked
>   std::string_view meaning;
> };
> struct KindRule {
>   std::string_view kind;
>   std::string_view meaning;
>   std::span<const RoleRule> roles;
>   bool needs_source;  // a pattern or a mirror: it must say what it is a pattern of
> };
>
> // Every standard kind of feature, in a fixed order. The last two are for what is not a standard
> // feature: "base" (the body the others are cut from or added to) and "other".
> std::span<const KindRule> catalogue();
> const KindRule* kind_rule(std::string_view kind);  // null for an unknown kind
> // What a role of a kind must do. A role the kind does not list must show somewhere.
> Expect expect_of(std::string_view kind, std::string_view role);
>
> // -------------------------------------------------------------------------------- the lookups
> // What is wrong with the records themselves: ids, kinds, names used twice, parameters that do
> // not exist. A maker or a face that is no longer in the graph is NOT wrong here: it is a state
> // the feature is in (missing), and a file may hold it.
> std::vector<Diagnostic> validate(const Features& features, const Graph& graph);
>
> // The feature a surface belongs to, and under which name. First a feature that names the face,
> // then one that owns the node or a node above it. Null feature id: none.
> struct Owner {
>   FeatureId feature;
>   std::string role;  // empty: the face is under a maker of the feature but has no name
>   std::uint32_t number = 0;
> };
> Owner owner_of(const Features& features, const Graph& graph, const FaceOrigin& face);
>
> // How a reference was resolved. There is no "nearest face" and no other guess: a name that is
> // not found is reported as not found.
> enum class Found : std::uint8_t {
>   ByName,    // the feature has the face, and its node is in the graph
>   Waiting,   // found, but the feature or the face's node is suppressed
>   Missing,   // the feature names the face, and its node was deleted
>   NotFound,  // no such feature, or it has no face of that role and number
> };
> std::string_view found_name(Found);
> struct Resolved {
>   Found how = Found::NotFound;
>   std::vector<FaceOrigin> faces;  // empty unless ByName or Waiting
> };
> Resolved resolve(const Features& features, const Graph& graph, const FaceRef& ref);
>
> // Every reference the features hold (their inputs), counted by how it resolved.
> struct ReferenceCount {
>   std::uint64_t by_name = 0;
>   std::uint64_t waiting = 0;
>   std::uint64_t missing = 0;
>   std::uint64_t not_found = 0;
>   std::uint64_t total() const { return by_name + waiting + missing + not_found; }
> };
> ReferenceCount count_references(const Features& features, const Graph& graph);
>
> }  // namespace fg::graph
> ```
<!-- context:end -->

## Connections
- [[Datum]] - `contains` [EXTRACTED]
- [[DatumId]] - `contains` [EXTRACTED]
- [[DatumKind]] - `contains` [EXTRACTED]
- [[Expect]] - `contains` [EXTRACTED]
- [[FaceName]] - `contains` [EXTRACTED]
- [[FaceOrigin]] - `contains` [EXTRACTED]
- [[FaceRef]] - `contains` [EXTRACTED]
- [[Feature]] - `contains` [EXTRACTED]
- [[FeatureId]] - `contains` [EXTRACTED]
- [[Features]] - `contains` [EXTRACTED]
- [[Features as built in step 2c Feature, FaceName, FaceRef, Datum and a catalogue of 27 kinds in fggraph, stored in the shape file; owner_of and resolve by name only; not built recognition, datu_b82a127e]] - `rationale_for` [INFERRED]
- [[Found_4]] - `contains` [EXTRACTED]
- [[KindRule]] - `contains` [EXTRACTED]
- [[L12 a datum holds fixed numbers or parameters point, axis, plane or frame]] - `rationale_for` [INFERRED]
- [[L1 features, face names and datums are records beside the graph and are stored in the shape file; the file version stays 1]] - `rationale_for` [INFERRED]
- [[L7 a face name is (feature, role, number) and holds where the face comes from now; a rebuild keeps the names and moves their origins]] - `rationale_for` [INFERRED]
- [[Owner]] - `contains` [EXTRACTED]
- [[ReferenceCount]] - `contains` [EXTRACTED]
- [[Relation]] - `contains` [EXTRACTED]
- [[RelationKind]] - `contains` [EXTRACTED]
- [[Resolved]] - `contains` [EXTRACTED]
- [[RoleRule]] - `contains` [EXTRACTED]
- [[compare]] - `imports` [EXTRACTED]
- [[cstdint]] - `imports` [EXTRACTED]
- [[diagnostic.h]] - `imports` [EXTRACTED]
- [[edit_test.cpp]] - `imports` [EXTRACTED]
- [[face.cpp]] - `imports` [EXTRACTED]
- [[feature.cpp]] - `imports` [EXTRACTED]
- [[featurecheck.h]] - `imports` [EXTRACTED]
- [[feature_test.cpp]] - `imports` [EXTRACTED]
- [[features.cpp]] - `imports` [EXTRACTED]
- [[graph.h]] - `imports` [EXTRACTED]
- [[history.h]] - `imports` [EXTRACTED]
- [[probe.cpp]] - `imports` [EXTRACTED]
- [[scene.h]] - `imports` [EXTRACTED]
- [[shape.h]] - `imports` [EXTRACTED]
- [[span_51]] - `imports` [EXTRACTED]
- [[string_148]] - `imports` [EXTRACTED]
- [[string_view_45]] - `imports` [EXTRACTED]
- [[vector_167]] - `imports` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_185
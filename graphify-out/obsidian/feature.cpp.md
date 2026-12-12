---
source_file: "src/graph/feature.cpp"
type: "code"
community: "Community 225"
location: "L1"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_225
---

# feature.cpp

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

File [src/graph/feature.cpp](vscode://file/C:/Users/3agamawy/fieldgeom/src/graph/feature.cpp) · 435 lines

Recent commits:

- 2026-12-11 · `0749edafe` · Linux: the build runs on GitHub and passes, with the engine's own length of (x, y)
- 2026-12-05 · `b303582da` · feature layer: features over the graph, edits as commands, a state for every feature

Opening comment:

```cpp
// Sign convention: NEGATIVE inside (union = min). Units: millimetres.
```

> [!abstract]- Full source (435 lines)
> ```cpp
> // Sign convention: NEGATIVE inside (union = min). Units: millimetres.
> #include "fieldgeom/graph/feature.h"
>
> #include <algorithm>
> #include <cmath>
> #include <set>
> #include <utility>
>
> namespace fg::graph {
> namespace {
>
> using enum Expect;
>
> // The roles of each kind. A hole says with its roles what sort of hole it is: one that names an
> // "exit" goes through, one that names a "floor" is blind.
> constexpr RoleRule kHole[] = {
>     {"wall", Ring, true, "the round wall the tool leaves"},
>     {"floor", Some, false, "the bottom of a blind hole"},
>     {"entry", None, false, "the end of the tool on the side it enters: an opening"},
>     {"exit", None, false, "the end of the tool where it leaves a through hole: an opening"},
> };
> constexpr RoleRule kCounterbored[] = {
>     {"wall", Ring, true, "the wall of the narrow part"},
>     {"counterbore_wall", Ring, true, "the wall of the wide part"},
>     {"seat", Some, true, "the flat ring a screw head sits on"},
>     {"floor", Some, false, "the bottom of a blind hole"},
>     {"entry", None, false, "an opening"},
>     {"exit", None, false, "an opening"},
> };
> constexpr RoleRule kCountersunk[] = {
>     {"wall", Ring, true, "the wall of the hole"},
>     {"countersink", Ring, true, "the cone a screw head sits in"},
>     {"floor", Some, false, "the bottom of a blind hole"},
>     {"entry", None, false, "an opening"},
>     {"exit", None, false, "an opening"},
> };
> constexpr RoleRule kTapped[] = {
>     {"wall", Ring, true, "the wall the thread is cut into"},
>     {"floor", Some, false, "the bottom of a blind hole"},
>     {"entry", None, false, "an opening"},
>     {"exit", None, false, "an opening"},
> };
> constexpr RoleRule kPocket[] = {
>     {"floor", Some, true, "the bottom"},
>     {"wall", Some, true, "a side wall"},
>     {"entry", None, false, "the open side"},
> };
> constexpr RoleRule kSlot[] = {
>     {"wall", Some, true, "a side wall"},
>     {"floor", Some, false, "the bottom of a slot that does not go through"},
>     {"end", Some, false, "a closed end"},
>     {"entry", None, false, "the open side"},
> };
> constexpr RoleRule kStep[] = {
>     {"floor", Some, true, "the lower face"},
>     {"wall", Some, true, "the face between the two levels"},
> };
> constexpr RoleRule kBoss[] = {
>     {"side", Some, true, "the face around it"},
>     {"top", Some, true, "its top"},
> };
> constexpr RoleRule kRib[] = {
>     {"side", Some, true, "one of its two long faces"},
>     {"top", Some, false, "its free edge face"},
> };
> constexpr RoleRule kWeb[] = {
>     {"side", Some, true, "one of its two faces"},
> };
> constexpr RoleRule kDome[] = {
>     {"surface", Some, true, "the domed face"},
> };
> constexpr RoleRule kOneFace[] = {
>     {"face", Some, true, "the face it makes"},
> };
> constexpr RoleRule kShell[] = {
>     {"inner", Some, true, "an inner wall"},
>     {"opening", None, false, "a face that was removed to open the shell"},
> };
> constexpr RoleRule kShoulder[] = {
>     {"face", Ring, true, "the flat ring between two diameters"},
> };
> constexpr RoleRule kGroove[] = {
>     {"floor", Ring, true, "the bottom of the groove, all the way round"},
>     {"wall", Some, true, "one of its two side walls"},
> };
> constexpr RoleRule kThread[] = {
>     {"surface", Some, true, "the threaded face"},
> };
> constexpr RoleRule kEngraving[] = {
>     {"floor", Some, true, "the bottom of the cut"},
>     {"wall", Some, false, "a side of the cut"},
> };
> constexpr RoleRule kEmbossing[] = {
>     {"top", Some, true, "the raised face"},
>     {"side", Some, false, "a side of the raised part"},
> };
> constexpr RoleRule kDogbone[] = {
>     {"wall", Some, true, "the round relief in the corner"},
> };
>
> constexpr KindRule kCatalogue[] = {
>     {"hole", "a round hole, through or blind", kHole, false},
>     {"counterbored_hole", "a hole with a wider flat-bottomed part for a screw head", kCounterbored,
>      false},
>     {"countersunk_hole", "a hole with a conical seat for a screw head", kCountersunk, false},
>     {"tapped_hole", "a hole that carries a thread", kTapped, false},
>     {"pocket", "a closed recess with a floor", kPocket, false},
>     {"slot", "a recess that is long in one direction", kSlot, false},
>     {"step", "a lower level cut along an edge", kStep, false},
>     {"boss", "a raised stud or pad", kBoss, false},
>     {"rib", "a thin wall that stiffens", kRib, false},
>     {"web", "a thin wall between two bodies", kWeb, false},
>     {"dome", "a domed end", kDome, false},
>     {"chamfer", "a flat cut along an edge", kOneFace, false},
>     {"fillet", "a rounded edge", kOneFace, false},
>     {"blend", "a smooth face between two faces", kOneFace, false},
>     {"linear_pattern", "copies of a feature along a line", {}, true},
>     {"circular_pattern", "copies of a feature around an axis", {}, true},
>     {"mirror", "the copy of a feature on the other side of a plane", {}, true},
>     {"shell", "a body hollowed to a wall thickness", kShell, false},
>     {"draft", "a face tilted so the part leaves its mould", kOneFace, false},
>     {"shoulder", "a turned step between two diameters", kShoulder, false},
>     {"groove", "a turned channel around an axis", kGroove, false},
>     {"thread", "a screw thread", kThread, false},
>     {"engraving", "letters or a mark cut into a face", kEngraving, false},
>     {"embossing", "letters or a mark raised from a face", kEmbossing, false},
>     {"dogbone", "a round relief that lets a square corner take a square part", kDogbone, false},
>     {"base", "the body the other features are cut from or added to", {}, false},
>     {"other", "a piece of geometry that is none of the standard kinds", {}, false},
> };
>
> Diagnostic error(std::string_view code, std::uint64_t id, std::string_view type,
>                  std::string message) {
>   Diagnostic d;
>   d.severity = Severity::Error;
>   d.code = std::string(code);
>   d.entity_id = id;
>   d.entity_type = std::string(type);
>   d.message = std::move(message);
>   d.effect = "The features are not accepted.";
>   return d;
> }
>
> // Is `want` the node `from` or a node under it?
> bool reaches(const Graph& graph, NodeId from, NodeId want) {
>   std::vector<NodeId> open{from};
>   std::set<std::uint64_t> seen;
>   while (!open.empty()) {
>     const NodeId at = open.back();
>     open.pop_back();
>     if (at == want) {
>       return true;
>     }
>     if (!seen.insert(at.v).second) {
>       continue;
>     }
>     if (const Node* n = graph.find(at)) {
>       open.insert(open.end(), n->inputs.begin(), n->inputs.end());
>     }
>   }
>   return false;
> }
>
> }  // namespace
>
> std::string_view relation_name(RelationKind k) {
>   switch (k) {
>     case RelationKind::Owns:
>       return "owns";
>     case RelationKind::DependsOn:
>       return "depends_on";
>     case RelationKind::AdjacentTo:
>       return "adjacent_to";
>     case RelationKind::PatternOf:
>       return "pattern_of";
>   }
>   return "?";
> }
>
> std::string_view datum_name(DatumKind k) {
>   switch (k) {
>     case DatumKind::Point:
>       return "point";
>     case DatumKind::Axis:
>       return "axis";
>     case DatumKind::Plane:
>       return "plane";
>     case DatumKind::Frame:
>       return "frame";
>   }
>   return "?";
> }
>
> int datum_arg_count(DatumKind k) {
>   switch (k) {
>     case DatumKind::Point:
>       return 3;
>     case DatumKind::Axis:
>     case DatumKind::Plane:
>       return 6;
>     case DatumKind::Frame:
>       return 12;
>   }
>   return 0;
> }
>
> std::string_view expect_name(Expect e) {
>   switch (e) {
>     case Expect::Some:
>       return "shows somewhere";
>     case Expect::Ring:
>       return "shows all the way round";
>     case Expect::None:
>       return "shows nowhere";
>   }
>   return "?";
> }
>
> const Feature* Features::find(FeatureId id) const {
>   const auto it = std::lower_bound(list.begin(), list.end(), id,
>                                    [](const Feature& f, FeatureId want) { return f.id < want; });
>   return (it != list.end() && it->id == id) ? &*it : nullptr;
> }
>
> const Datum* Features::find_datum(DatumId id) const {
>   const auto it = std::lower_bound(datums.begin(), datums.end(), id,
>                                    [](const Datum& d, DatumId want) { return d.id < want; });
>   return (it != datums.end() && it->id == id) ? &*it : nullptr;
> }
>
> std::span<const KindRule> catalogue() { return kCatalogue; }
>
> const KindRule* kind_rule(std::string_view kind) {
>   for (const KindRule& k : kCatalogue) {
>     if (k.kind == kind) {
>       return &k;
>     }
>   }
>   return nullptr;
> }
>
> Expect expect_of(std::string_view kind, std::string_view role) {
>   if (const KindRule* k = kind_rule(kind)) {
>     for (const RoleRule& r : k->roles) {
>       if (r.role == role) {
>         return r.expect;
>       }
>     }
>   }
>   return Expect::Some;
> }
>
> std::vector<Diagnostic> validate(const Features& features, const Graph& graph) {
>   std::vector<Diagnostic> out;
>   std::uint64_t last = 0;
>   for (const Feature& f : features.list) {
>     const std::string who =
>         "feature #" + std::to_string(f.id.v) + (f.name.empty() ? "" : " \"" + f.name + "\"");
>     if (f.id.v <= last || f.id.v >= features.next_feature) {
>       out.push_back(error("feature.ids", f.id.v, "feature",
>                           who + ": features are kept by increasing id, each id once and below "
>                                 "the next id to give out"));
>     }
>     last = std::max(last, f.id.v);
>     if (kind_rule(f.kind) == nullptr) {
>       out.push_back(error("feature.kind", f.id.v, "feature",
>                           who + " is of kind \"" + f.kind +
>                               "\", which the catalogue does not have. Use \"other\" for what "
>                               "is none of the standard kinds"));
>     }
>     std::set<std::pair<std::string, std::uint32_t>> names;
>     for (const FaceName& n : f.faces) {
>       if (n.role.empty() || n.number == 0) {
>         out.push_back(error("feature.face_name", f.id.v, "feature",
>                             who + ": a face name needs a role and a number from 1"));
>       } else if (!names.emplace(n.role, n.number).second) {
>         out.push_back(error("feature.face_name", f.id.v, "feature",
>                             who + " has two faces called \"" + n.role + "\" " +
>                                 std::to_string(n.number) + ": a name stands for one face"));
>       }
>     }
>     for (const FaceRef& r : f.inputs) {
>       if (r.role.empty()) {
>         out.push_back(error("feature.reference", f.id.v, "feature",
>                             who + ": a reference to a face needs the role of the face"));
>       }
>     }
>     for (const Relation& r : f.relations) {
>       if (r.to == f.id || features.find(r.to) == nullptr) {
>         out.push_back(error("feature.reference", f.id.v, "feature",
>                             who + " is related (" + std::string(relation_name(r.kind)) +
>                                 ") to feature #" + std::to_string(r.to.v) +
>                                 ", which is itself or does not exist"));
>       }
>     }
>   }
>   last = 0;
>   for (const Datum& d : features.datums) {
>     const std::string who =
>         "datum #" + std::to_string(d.id.v) + (d.name.empty() ? "" : " \"" + d.name + "\"");
>     if (d.id.v <= last || d.id.v >= features.next_datum) {
>       out.push_back(error("datum.ids", d.id.v, "datum",
>                           who + ": datums are kept by increasing id, each id once and below "
>                                 "the next id to give out"));
>     }
>     last = std::max(last, d.id.v);
>     if (static_cast<int>(d.args.size()) != datum_arg_count(d.kind)) {
>       out.push_back(error("datum.args", d.id.v, "datum",
>                           who + ": " + std::string(datum_name(d.kind)) + " takes " +
>                               std::to_string(datum_arg_count(d.kind)) + " numbers, but has " +
>                               std::to_string(d.args.size())));
>       continue;
>     }
>     bool finite = true;
>     for (const Scalar& s : d.args) {
>       finite = finite && std::isfinite(graph.value(s));  // a parameter that is not there is NaN
>     }
>     if (!finite) {
>       out.push_back(error("datum.args", d.id.v, "datum",
>                           who + ": one of its numbers is not finite, or is a parameter that "
>                                 "does not exist"));
>       continue;
>     }
>     // A direction must have a length: an axis, a normal, the three axes of a frame.
>     // The numbers are finite here, so it has one when a number of the three is not zero.
>     const auto has_length = [&](std::size_t at) {
>       return graph.value(d.args[at]) != 0.0 || graph.value(d.args[at + 1]) != 0.0 ||
>              graph.value(d.args[at + 2]) != 0.0;
>     };
>     bool directed = true;
>     for (std::size_t at = 3; at + 2 < d.args.size(); at += 3) {
>       directed = directed && has_length(at);
>     }
>     if (!directed) {
>       out.push_back(
>           error("datum.args", d.id.v, "datum", who + ": a direction of length 0 points nowhere"));
>     }
>   }
>   return out;
> }
>
> Owner owner_of(const Features& features, const Graph& graph, const FaceOrigin& face) {
>   for (const Feature& f : features.list) {
>     for (const FaceName& n : f.faces) {
>       if (n.origin == face) {
>         return {f.id, n.role, n.number};
>       }
>     }
>   }
>   for (const Feature& f : features.list) {
>     for (const NodeId maker : f.makers) {
>       if (reaches(graph, maker, face.node)) {
>         return {f.id, {}, 0};
>       }
>     }
>   }
>   return {};
> }
>
> Resolved resolve(const Features& features, const Graph& graph, const FaceRef& ref) {
>   Resolved out;
>   const Feature* f = features.find(ref.feature);
>   if (f == nullptr) {
>     return out;
>   }
>   bool waiting = f->suppressed;
>   for (const NodeId maker : f->makers) {
>     const Node* n = graph.find(maker);
>     waiting = waiting || (n != nullptr && n->suppressed);
>   }
>   bool any = false;
>   bool gone = false;
>   for (const FaceName& name : f->faces) {
>     if (name.role != ref.role || (ref.number != 0 && name.number != ref.number)) {
>       continue;
>     }
>     any = true;
>     const Node* n = graph.find(name.origin.node);
>     if (n == nullptr) {
>       gone = true;
>       continue;
>     }
>     waiting = waiting || n->suppressed;
>     out.faces.push_back(name.origin);
>   }
>   if (!any) {
>     return out;
>   }
>   if (gone) {
>     out.faces.clear();
>     out.how = Found::Missing;
>     return out;
>   }
>   out.how = waiting ? Found::Waiting : Found::ByName;
>   return out;
> }
>
> std::string_view found_name(Found f) {
>   switch (f) {
>     case Found::ByName:
>       return "by name";
>     case Found::Waiting:
>       return "waiting";
>     case Found::Missing:
>       return "missing";
>     case Found::NotFound:
>       return "not found";
>   }
>   return "?";
> }
>
> ReferenceCount count_references(const Features& features, const Graph& graph) {
>   ReferenceCount out;
>   for (const Feature& f : features.list) {
>     for (const FaceRef& r : f.inputs) {
>       switch (resolve(features, graph, r).how) {
>         case Found::ByName:
>           ++out.by_name;
>           break;
>         case Found::Waiting:
>           ++out.waiting;
>           break;
>         case Found::Missing:
>           ++out.missing;
>           break;
>         case Found::NotFound:
>           ++out.not_found;
>           break;
>       }
>     }
>   }
>   return out;
> }
>
> }  // namespace fg::graph
> ```
<!-- context:end -->

## Connections
- [[Featuresfind()]] - `contains` [EXTRACTED]
- [[Featuresfind_datum()]] - `contains` [EXTRACTED]
- [[L2 the kinds of feature are a fixed catalogue of 27, each with a rule for how its named faces must show somewhere, all the way round, or nowhere]] - `rationale_for` [INFERRED]
- [[L6 a reference is resolved by its name only (by name, waiting, missing, not found); no code picks the nearest face]] - `rationale_for` [INFERRED]
- [[One static library, fieldgeom, with sources grouped by module; the layering test, not separate targets, checks which module may include which]] - `references` [EXTRACTED]
- [[algorithm]] - `imports` [EXTRACTED]
- [[catalogue()]] - `contains` [EXTRACTED]
- [[cmath]] - `imports` [EXTRACTED]
- [[count_references()]] - `contains` [EXTRACTED]
- [[datum_arg_count()]] - `contains` [EXTRACTED]
- [[datum_name()]] - `contains` [EXTRACTED]
- [[error()_1]] - `contains` [EXTRACTED]
- [[expect_name()]] - `contains` [EXTRACTED]
- [[expect_of()]] - `contains` [EXTRACTED]
- [[feature.h]] - `imports` [EXTRACTED]
- [[found_name()]] - `contains` [EXTRACTED]
- [[kind_rule()]] - `contains` [EXTRACTED]
- [[owner_of()]] - `contains` [EXTRACTED]
- [[reaches()]] - `contains` [EXTRACTED]
- [[relation_name()]] - `contains` [EXTRACTED]
- [[resolve()]] - `contains` [EXTRACTED]
- [[set_12]] - `imports` [EXTRACTED]
- [[utility]] - `imports` [EXTRACTED]
- [[validate()]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_225
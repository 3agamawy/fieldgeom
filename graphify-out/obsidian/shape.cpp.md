---
source_file: "src/graph/shape.cpp"
type: "code"
community: "Community 344"
location: "L1"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_344
---

# shape.cpp

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

File [src/graph/shape.cpp](vscode://file/C:/Users/3agamawy/fieldgeom/src/graph/shape.cpp) · 817 lines

Recent commits:

- 2026-12-11 · `1777200ea` · Phase 1 up to Gate 1: steps 1 to 7, shapes in Python, viewer sizes, five planned steps
- 2026-12-05 · `b303582da` · feature layer: features over the graph, edits as commands, a state for every feature
- 2026-12-05 · `bd78b524d` · graph: the shape file, a graph saved as JSON and read back strictly

Opening comment:

```cpp
// Sign convention: NEGATIVE inside (union = min). Units: millimetres.
```

> [!abstract]- Full source (817 lines)
> ```cpp
> // Sign convention: NEGATIVE inside (union = min). Units: millimetres.
> #include "fieldgeom/graph/shape.h"
>
> #include <algorithm>
> #include <array>
> #include <utility>
> #include <vector>
>
> #include "fieldgeom/core/json.h"
> #include "fieldgeom/core/json_value.h"
>
> namespace fg::graph {
> namespace {
>
> using Type = JsonValue::Type;
>
> constexpr char kHex[] = "0123456789abcdef";
>
> std::string hex_of(const ResourceId& id) {
>   std::string out;
>   for (const std::uint8_t byte : id.hash) {
>     out += kHex[byte >> 4];
>     out += kHex[byte & 15];
>   }
>   return out;
> }
>
> bool hex_to(std::string_view text, ResourceId& id) {
>   if (text.size() != 2 * id.hash.size()) {
>     return false;
>   }
>   for (std::size_t i = 0; i < text.size(); ++i) {
>     const char c = text[i];
>     int digit = 0;
>     if (c >= '0' && c <= '9') {
>       digit = c - '0';
>     } else if (c >= 'a' && c <= 'f') {
>       digit = c - 'a' + 10;
>     } else {
>       return false;
>     }
>     std::uint8_t& byte = id.hash[i / 2];
>     byte = static_cast<std::uint8_t>(i % 2 == 0 ? digit << 4 : byte | digit);
>   }
>   return true;
> }
>
> const char* type_name(Type t) {
>   switch (t) {
>     case Type::Null:
>       return "null";
>     case Type::Bool:
>       return "true or false";
>     case Type::Number:
>       return "a number";
>     case Type::String:
>       return "text";
>     case Type::Array:
>       return "a list";
>     case Type::Object:
>       return "an object";
>   }
>   return "?";
> }
>
> std::string known_kinds() {
>   std::string out;
>   for (int i = 0; i < kKindCount; ++i) {
>     out += (i == 0 ? "" : ", ");
>     out += kind_name(static_cast<Kind>(i));
>   }
>   return out;
> }
>
> // Reads the document into nodes and parameters, collecting every fault it can name.
> class Reader {
>  public:
>   explicit Reader(Diagnostics& found) : found_(found) {}
>
>   bool read(const JsonValue& doc, Shape& out) {
>     // "fieldgeom_shape" is the earlier spelling of "schema_version": read, and never written.
>     const JsonValue* now = doc.type == Type::Object ? doc.get("schema_version") : nullptr;
>     const JsonValue* earlier = doc.type == Type::Object ? doc.get("fieldgeom_shape") : nullptr;
>     if (now == nullptr && earlier == nullptr) {
>       fail("shape.not_a_shape", doc.line,
>            "this JSON document is not a shape: it has no \"schema_version\" member");
>       return false;
>     }
>     if (now != nullptr && earlier != nullptr) {
>       fail("shape.version", earlier->line,
>            "the file states its version twice, as \"schema_version\" and under the earlier name "
>            "\"fieldgeom_shape\": only one of them may be there");
>       return false;
>     }
>     const JsonValue& version = now != nullptr ? *now : *earlier;
>     if (version.type != Type::Number || !version.is_count || version.count == 0) {
>       fail("shape.version", version.line,
>            std::string("\"") + (now != nullptr ? "schema_version" : "fieldgeom_shape") +
>                "\" must be the version of the layout, a whole number from 1");
>       return false;
>     }
>     if (version.count != kShapeVersion) {
>       fail("shape.version", version.line,
>            "the file has layout version " + std::to_string(version.count) +
>                ", and this program reads version " + std::to_string(kShapeVersion));
>       return false;
>     }
>     // Names that version 1 holds back for what is to come (docs/specs/SHAPE_FORMAT.md).
>     for (const char* held : {"profiles", "revolves"}) {
>       if (const JsonValue* v = doc.get(held)) {
>         fail("shape.reserved", v->line,
>              std::string("the file has a member \"") + held +
>                  "\", which is reserved: it is a name of version 1 that no file may use yet");
>       }
>     }
>     known(doc, "the file",
>           {"schema_version", "fieldgeom_shape", "units", "root", "next_ids", "params", "nodes",
>            "datums", "features", "profiles", "revolves"});
>     if (const JsonValue* units = doc.get("units")) {
>       if (units->type != Type::String || units->text != "mm") {
>         fail("shape.units", units->line, "\"units\" must be \"mm\": a shape is in millimetres");
>       }
>     }
>
>     std::vector<Param> params;
>     if (const JsonValue* list = member(doc, "the file", "params", Type::Array, false)) {
>       for (const JsonValue& item : list->items) {
>         param(item, params);
>       }
>     }
>     std::vector<Node> nodes;
>     if (const JsonValue* list = member(doc, "the file", "nodes", Type::Array, true)) {
>       for (const JsonValue& item : list->items) {
>         node(item, nodes);
>       }
>     }
>     std::uint64_t root = 0;
>     const JsonValue* root_at = member(doc, "the file", "root", Type::Number, true);
>     if (root_at != nullptr && !id(*root_at, "\"root\"", root)) {
>       root_at = nullptr;
>     }
>     Features features;
>     if (const JsonValue* list = member(doc, "the file", "datums", Type::Array, false)) {
>       for (const JsonValue& item : list->items) {
>         datum(item, features.datums);
>       }
>     }
>     if (const JsonValue* list = member(doc, "the file", "features", Type::Array, false)) {
>       for (const JsonValue& item : list->items) {
>         feature(item, features.list);
>       }
>     }
>     // The next id of each kind: the one after the last in the file, unless the file says more.
>     std::uint64_t next[4] = {nodes.empty() ? 1 : nodes.back().id.v + 1,
>                              params.empty() ? 1 : params.back().id.v + 1,
>                              features.list.empty() ? 1 : features.list.back().id.v + 1,
>                              features.datums.empty() ? 1 : features.datums.back().id.v + 1};
>     if (const JsonValue* stated = member(doc, "the file", "next_ids", Type::Array, false)) {
>       const std::size_t count = stated->items.size();
>       std::uint64_t given[4] = {next[0], next[1], next[2], next[3]};
>       bool whole = count == 2 || count == 4;
>       for (std::size_t i = 0; whole && i < count; ++i) {
>         whole = id(stated->items[i], "\"next_ids\"", given[i]);
>       }
>       if (!whole) {
>         fail("shape.value", stated->line,
>              "\"next_ids\" must be two or four whole numbers: the next id of a node and of a "
>              "parameter, then of a feature and of a datum");
>       } else if (given[0] < next[0] || given[1] < next[1] || given[2] < next[2] ||
>                  given[3] < next[3]) {
>         fail("shape.ids", stated->line,
>              "\"next_ids\" names an id that is already in use: ids are never given out twice");
>       } else {
>         std::copy(given, given + 4, next);
>       }
>     }
>     features.next_feature = next[2];
>     features.next_datum = next[3];
>     const std::uint64_t next_node = next[0];
>     const std::uint64_t next_param = next[1];
>     if (!ok_) {
>       return false;
>     }
>
>     // Every reference must lead somewhere: a file is never half understood.
>     const auto has_node = [&](std::uint64_t want) {
>       for (const Node& n : nodes) {
>         if (n.id.v == want) {
>           return true;
>         }
>       }
>       return false;
>     };
>     const auto has_param = [&](std::uint64_t want) {
>       for (const Param& p : params) {
>         if (p.id.v == want) {
>           return true;
>         }
>       }
>       return false;
>     };
>     for (std::size_t i = 0; i < nodes.size(); ++i) {
>       const Node& n = nodes[i];
>       for (const NodeId input : n.inputs) {
>         if (!has_node(input.v)) {
>           fail("shape.reference", node_lines_[i],
>                "node #" + std::to_string(n.id.v) + " takes node #" + std::to_string(input.v) +
>                    " as an input, and the file has no such node");
>         }
>       }
>       for (const Scalar& s : n.args) {
>         const ParamId* p = std::get_if<ParamId>(&s);
>         if (p != nullptr && !has_param(p->v)) {
>           fail("shape.reference", node_lines_[i],
>                "node #" + std::to_string(n.id.v) + " uses parameter #" + std::to_string(p->v) +
>                    ", and the file has no such parameter");
>         }
>       }
>     }
>     if (root_at != nullptr && !has_node(root)) {
>       fail("shape.root", root_at->line,
>            "\"root\" is " + std::to_string(root) + ", and the file has no node with that id");
>     }
>     if (!ok_) {
>       return false;
>     }
>
>     Shape shape;
>     shape.root = NodeId{root};
>     if (!Graph::restore(std::move(nodes), std::move(params), next_node, next_param, shape.graph)) {
>       fail("shape.ids", doc.line, "the ids of the file cannot be those of one graph");
>       return false;
>     }
>     shape.features = std::move(features);
>     // Every node by itself, also one that the shape does not use, and then the graph under the
>     // root.
>     std::vector<Diagnostic> wrong = shape.graph.check_nodes();
>     for (Diagnostic& d : shape.graph.validate(shape.root)) {
>       const bool said = std::any_of(wrong.begin(), wrong.end(), [&d](const Diagnostic& w) {
>         return w.code == d.code && w.entity_id == d.entity_id && w.message == d.message;
>       });
>       if (!said) {
>         wrong.push_back(std::move(d));
>       }
>     }
>     const std::vector<Diagnostic> records = validate(shape.features, shape.graph);
>     wrong.insert(wrong.end(), records.begin(), records.end());
>     for (Diagnostic& d : wrong) {
>       ok_ = ok_ && d.severity != Severity::Error;
>       found_.add(std::move(d));
>     }
>     if (!ok_) {
>       return false;
>     }
>     out = std::move(shape);
>     return true;
>   }
>
>  private:
>   void fail(std::string_view code, std::uint32_t line, std::string message) {
>     found_.add(Severity::Error, code, SourceRef{}, line, std::move(message),
>                "The shape is not loaded.");
>     ok_ = false;
>   }
>
>   // Refuses every member whose name is not in `names`.
>   void known(const JsonValue& object, const std::string& who,
>              std::initializer_list<std::string_view> names) {
>     for (const auto& m : object.members) {
>       bool found = false;
>       for (const std::string_view name : names) {
>         found = found || m.first == name;
>       }
>       if (!found) {
>         fail("shape.unknown_member", m.second.line,
>              who + " has a member \"" + m.first + "\", which this program does not know");
>       }
>     }
>   }
>
>   // The member with this name when it has the right type. Null, with the reason reported, when
>   // it has another type or when it is required and missing.
>   const JsonValue* member(const JsonValue& object, const std::string& who, std::string_view name,
>                           Type type, bool required) {
>     const JsonValue* v = object.get(name);
>     if (v == nullptr) {
>       if (required) {
>         fail("shape.missing", object.line, who + " has no \"" + std::string(name) + "\" member");
>       }
>       return nullptr;
>     }
>     if (v->type != type) {
>       fail("shape.value", v->line,
>            "\"" + std::string(name) + "\" of " + who + " must be " + type_name(type) + ", but is " +
>                type_name(v->type));
>       return nullptr;
>     }
>     return v;
>   }
>
>   // An id: a whole number from 1.
>   bool id(const JsonValue& v, const std::string& what, std::uint64_t& out) {
>     if (v.type != Type::Number || !v.is_count || v.count == 0) {
>       fail("shape.value", v.line, what + " must be an id: a whole number from 1");
>       return false;
>     }
>     out = v.count;
>     return true;
>   }
>
>   void param(const JsonValue& item, std::vector<Param>& params) {
>     if (item.type != Type::Object) {
>       fail("shape.value", item.line, "a parameter must be an object");
>       return;
>     }
>     known(item, "a parameter", {"id", "name", "value"});
>     Param p;
>     const JsonValue* at = member(item, "a parameter", "id", Type::Number, true);
>     if (at == nullptr || !id(*at, "the \"id\" of a parameter", p.id.v)) {
>       return;
>     }
>     const std::string who = "parameter #" + std::to_string(p.id.v);
>     if (!params.empty() && p.id.v <= params.back().id.v) {
>       fail("shape.ids", at->line,
>            who + " comes after #" + std::to_string(params.back().id.v) +
>                ": parameters are listed by increasing id, each id once");
>       return;
>     }
>     if (const JsonValue* name = member(item, who, "name", Type::String, false)) {
>       p.name = name->text;
>     }
>     const JsonValue* value = member(item, who, "value", Type::Number, true);
>     if (value == nullptr) {
>       return;
>     }
>     p.value = value->number;
>     params.push_back(std::move(p));
>   }
>
>   void node(const JsonValue& item, std::vector<Node>& nodes) {
>     if (item.type != Type::Object) {
>       fail("shape.value", item.line, "a node must be an object");
>       return;
>     }
>     known(item, "a node", {"id", "kind", "name", "inputs", "args", "resources", "suppressed"});
>     Node n;
>     const JsonValue* at = member(item, "a node", "id", Type::Number, true);
>     if (at == nullptr || !id(*at, "the \"id\" of a node", n.id.v)) {
>       return;
>     }
>     const std::string who = "node #" + std::to_string(n.id.v);
>     if (!nodes.empty() && n.id.v <= nodes.back().id.v) {
>       fail("shape.ids", at->line,
>            who + " comes after #" + std::to_string(nodes.back().id.v) +
>                ": nodes are listed by increasing id, each id once");
>       return;
>     }
>     bool good = true;
>     if (const JsonValue* kind = member(item, who, "kind", Type::String, true)) {
>       bool found = false;
>       for (int i = 0; i < kKindCount && !found; ++i) {
>         if (kind_name(static_cast<Kind>(i)) == kind->text) {
>           n.kind = static_cast<Kind>(i);
>           found = true;
>         }
>       }
>       if (!found) {
>         fail("shape.kind", kind->line,
>              who + " is of kind \"" + kind->text +
>                  "\", which is no kind of node (the kinds: " + known_kinds() + ")");
>         good = false;
>       } else if (n.kind == Kind::Profile2D || n.kind == Kind::Revolve || n.kind == Kind::Sweep) {
>         fail("shape.reserved", kind->line,
>              who + " is of kind \"" + kind->text +
>                  "\", which is reserved: it is a name of version 1 that no file may use yet");
>         good = false;
>       }
>     } else {
>       good = false;
>     }
>     if (const JsonValue* name = member(item, who, "name", Type::String, false)) {
>       n.name = name->text;
>     }
>     if (const JsonValue* inputs = member(item, who, "inputs", Type::Array, false)) {
>       for (const JsonValue& input : inputs->items) {
>         std::uint64_t to = 0;
>         if (id(input, "an input of " + who, to)) {
>           n.inputs.push_back(NodeId{to});
>         } else {
>           good = false;
>         }
>       }
>     }
>     if (const JsonValue* args = member(item, who, "args", Type::Array, false)) {
>       good = scalars(*args, who, n.args) && good;
>     }
>     if (const JsonValue* resources = member(item, who, "resources", Type::Array, false)) {
>       for (const JsonValue& r : resources->items) {
>         ResourceId to;
>         if (r.type == Type::String && hex_to(r.text, to)) {
>           n.resources.push_back(to);
>         } else {
>           fail("shape.value", r.line,
>                "a resource of " + who +
>                    " must be a content id: 64 hexadecimal digits, a to f small");
>           good = false;
>         }
>       }
>     }
>     if (const JsonValue* suppressed = member(item, who, "suppressed", Type::Bool, false)) {
>       n.suppressed = suppressed->flag;
>     }
>     if (good) {
>       node_lines_.push_back(item.line);
>       nodes.push_back(std::move(n));
>     }
>   }
>
>   // A list of numbers, each a number or {"param": id}.
>   bool scalars(const JsonValue& list, const std::string& who, std::vector<Scalar>& out) {
>     bool good = true;
>     for (const JsonValue& arg : list.items) {
>       if (arg.type == Type::Number) {
>         out.emplace_back(arg.number);
>         continue;
>       }
>       std::uint64_t to = 0;
>       if (arg.type == Type::Object && arg.members.size() == 1 && arg.get("param") != nullptr &&
>           id(*arg.get("param"), "a parameter used by " + who, to)) {
>         out.emplace_back(ParamId{to});
>         continue;
>       }
>       fail("shape.value", arg.line,
>            "a number of " + who + " must be a number or {\"param\": id}, but is " +
>                type_name(arg.type));
>       good = false;
>     }
>     return good;
>   }
>
>   // A whole number that fits 32 bits: the number of a face.
>   bool small(const JsonValue& v, const std::string& what, std::uint32_t& out) {
>     if (v.type != Type::Number || !v.is_count || v.count > 0xffffffffULL) {
>       fail("shape.value", v.line, what + " must be a whole number from 0");
>       return false;
>     }
>     out = static_cast<std::uint32_t>(v.count);
>     return true;
>   }
>
>   void datum(const JsonValue& item, std::vector<Datum>& datums) {
>     if (item.type != Type::Object) {
>       fail("shape.value", item.line, "a datum must be an object");
>       return;
>     }
>     known(item, "a datum", {"id", "kind", "name", "args"});
>     Datum d;
>     const JsonValue* at = member(item, "a datum", "id", Type::Number, true);
>     if (at == nullptr || !id(*at, "the \"id\" of a datum", d.id.v)) {
>       return;
>     }
>     const std::string who = "datum #" + std::to_string(d.id.v);
>     if (!datums.empty() && d.id.v <= datums.back().id.v) {
>       fail("shape.ids", at->line,
>            who + " comes after #" + std::to_string(datums.back().id.v) +
>                ": datums are listed by increasing id, each id once");
>       return;
>     }
>     bool good = false;
>     if (const JsonValue* kind = member(item, who, "kind", Type::String, true)) {
>       for (const DatumKind k :
>            {DatumKind::Point, DatumKind::Axis, DatumKind::Plane, DatumKind::Frame}) {
>         if (datum_name(k) == kind->text) {
>           d.kind = k;
>           good = true;
>         }
>       }
>       if (!good) {
>         fail("shape.kind", kind->line,
>              who + " is of kind \"" + kind->text +
>                  "\", which is no kind of datum (the kinds: point, axis, plane, frame)");
>       }
>     }
>     if (const JsonValue* name = member(item, who, "name", Type::String, false)) {
>       d.name = name->text;
>     }
>     if (const JsonValue* args = member(item, who, "args", Type::Array, true)) {
>       good = scalars(*args, who, d.args) && good;
>     } else {
>       good = false;
>     }
>     if (good) {
>       datums.push_back(std::move(d));
>     }
>   }
>
>   void feature(const JsonValue& item, std::vector<Feature>& features) {
>     if (item.type != Type::Object) {
>       fail("shape.value", item.line, "a feature must be an object");
>       return;
>     }
>     known(item, "a feature",
>           {"id", "kind", "name", "makers", "faces", "inputs", "relations", "note", "suppressed"});
>     Feature f;
>     const JsonValue* at = member(item, "a feature", "id", Type::Number, true);
>     if (at == nullptr || !id(*at, "the \"id\" of a feature", f.id.v)) {
>       return;
>     }
>     const std::string who = "feature #" + std::to_string(f.id.v);
>     if (!features.empty() && f.id.v <= features.back().id.v) {
>       fail("shape.ids", at->line,
>            who + " comes after #" + std::to_string(features.back().id.v) +
>                ": features are listed by increasing id, each id once");
>       return;
>     }
>     bool good = true;
>     if (const JsonValue* kind = member(item, who, "kind", Type::String, true)) {
>       f.kind = kind->text;  // whether the catalogue has it is checked with the other records
>     } else {
>       good = false;
>     }
>     if (const JsonValue* name = member(item, who, "name", Type::String, false)) {
>       f.name = name->text;
>     }
>     if (const JsonValue* makers = member(item, who, "makers", Type::Array, false)) {
>       for (const JsonValue& maker : makers->items) {
>         std::uint64_t to = 0;
>         if (id(maker, "a maker of " + who, to)) {
>           f.makers.push_back(NodeId{to});
>         } else {
>           good = false;
>         }
>       }
>     }
>     if (const JsonValue* faces = member(item, who, "faces", Type::Array, false)) {
>       for (const JsonValue& face : faces->items) {
>         FaceName n;
>         if (face.type != Type::Object) {
>           fail("shape.value", face.line, "a face of " + who + " must be an object");
>           good = false;
>           continue;
>         }
>         known(face, "a face of " + who, {"role", "number", "node", "face"});
>         const JsonValue* role = member(face, "a face of " + who, "role", Type::String, true);
>         const JsonValue* node = member(face, "a face of " + who, "node", Type::Number, true);
>         const JsonValue* index = member(face, "a face of " + who, "face", Type::Number, true);
>         const JsonValue* number = member(face, "a face of " + who, "number", Type::Number, false);
>         if (role == nullptr || node == nullptr || index == nullptr ||
>             !id(*node, "the node of a face of " + who, n.origin.node.v) ||
>             !small(*index, "the face number of a face of " + who, n.origin.face) ||
>             (number != nullptr && !small(*number, "the number of a face of " + who, n.number))) {
>           good = false;
>           continue;
>         }
>         n.role = role->text;
>         f.faces.push_back(std::move(n));
>       }
>     }
>     if (const JsonValue* inputs = member(item, who, "inputs", Type::Array, false)) {
>       for (const JsonValue& input : inputs->items) {
>         FaceRef r;
>         if (input.type != Type::Object) {
>           fail("shape.value", input.line, "an input of " + who + " must be an object");
>           good = false;
>           continue;
>         }
>         known(input, "an input of " + who, {"feature", "role", "number"});
>         const JsonValue* to = member(input, "an input of " + who, "feature", Type::Number, true);
>         const JsonValue* role = member(input, "an input of " + who, "role", Type::String, true);
>         const JsonValue* number =
>             member(input, "an input of " + who, "number", Type::Number, false);
>         if (to == nullptr || role == nullptr ||
>             !id(*to, "the feature of an input of " + who, r.feature.v) ||
>             (number != nullptr && !small(*number, "the number of an input of " + who, r.number))) {
>           good = false;
>           continue;
>         }
>         r.role = role->text;
>         f.inputs.push_back(std::move(r));
>       }
>     }
>     if (const JsonValue* relations = member(item, who, "relations", Type::Array, false)) {
>       for (const JsonValue& relation : relations->items) {
>         Relation r;
>         if (relation.type != Type::Object) {
>           fail("shape.value", relation.line, "a relation of " + who + " must be an object");
>           good = false;
>           continue;
>         }
>         known(relation, "a relation of " + who, {"kind", "to"});
>         const JsonValue* kind =
>             member(relation, "a relation of " + who, "kind", Type::String, true);
>         const JsonValue* to = member(relation, "a relation of " + who, "to", Type::Number, true);
>         if (kind == nullptr || to == nullptr ||
>             !id(*to, "the feature a relation of " + who + " leads to", r.to.v)) {
>           good = false;
>           continue;
>         }
>         bool named = false;
>         for (const RelationKind k : {RelationKind::Owns, RelationKind::DependsOn,
>                                      RelationKind::AdjacentTo, RelationKind::PatternOf}) {
>           if (relation_name(k) == kind->text) {
>             r.kind = k;
>             named = true;
>           }
>         }
>         if (!named) {
>           fail("shape.kind", kind->line,
>                who + " has a relation of kind \"" + kind->text +
>                    "\" (the kinds: owns, depends_on, adjacent_to, pattern_of)");
>           good = false;
>           continue;
>         }
>         f.relations.push_back(r);
>       }
>     }
>     if (const JsonValue* note = member(item, who, "note", Type::String, false)) {
>       f.note = note->text;
>     }
>     if (const JsonValue* suppressed = member(item, who, "suppressed", Type::Bool, false)) {
>       f.suppressed = suppressed->flag;
>     }
>     if (good) {
>       features.push_back(std::move(f));
>     }
>   }
>
>   Diagnostics& found_;
>   bool ok_ = true;
>   std::vector<std::uint32_t> node_lines_;  // of each node kept, in the same order
> };
>
> }  // namespace
>
> std::string to_json(const Shape& shape) {
>   const Graph& g = shape.graph;
>   JsonWriter j;
>   j.begin_object();
>   j.key("schema_version").count(kShapeVersion);
>   j.key("units").text("mm");
>   j.key("root").count(shape.root.v);
>   const Features& fs = shape.features;
>   const std::uint64_t node_after = g.nodes().empty() ? 1 : g.nodes().back().id.v + 1;
>   const std::uint64_t param_after = g.params().empty() ? 1 : g.params().back().id.v + 1;
>   const std::uint64_t feature_after = fs.list.empty() ? 1 : fs.list.back().id.v + 1;
>   const std::uint64_t datum_after = fs.datums.empty() ? 1 : fs.datums.back().id.v + 1;
>   const bool records_ahead = fs.next_feature != feature_after || fs.next_datum != datum_after;
>   if (g.next_node_id() != node_after || g.next_param_id() != param_after || records_ahead) {
>     j.key("next_ids").begin_array(true);
>     j.count(g.next_node_id()).count(g.next_param_id());
>     if (records_ahead) {
>       j.count(fs.next_feature).count(fs.next_datum);
>     }
>     j.end_array();
>   }
>   const auto scalars = [&](const std::vector<Scalar>& list) {
>     j.begin_array();
>     for (const Scalar& s : list) {
>       if (const double* number = std::get_if<double>(&s)) {
>         j.exact(*number);
>       } else {
>         j.begin_object();
>         j.key("param").count(std::get<ParamId>(s).v);
>         j.end_object();
>       }
>     }
>     j.end_array();
>   };
>   j.key("params").begin_array();
>   for (const Param& p : g.params()) {
>     j.begin_object(true);
>     j.key("id").count(p.id.v);
>     j.key("name").text(p.name);
>     j.key("value").exact(p.value);
>     j.end_object();
>   }
>   j.end_array();
>   j.key("nodes").begin_array();
>   for (const Node& n : g.nodes()) {
>     j.begin_object(true);
>     j.key("id").count(n.id.v);
>     j.key("kind").text(kind_name(n.kind));
>     if (!n.name.empty()) {
>       j.key("name").text(n.name);
>     }
>     if (!n.inputs.empty()) {
>       j.key("inputs").begin_array();
>       for (const NodeId input : n.inputs) {
>         j.count(input.v);
>       }
>       j.end_array();
>     }
>     if (!n.args.empty()) {
>       j.key("args");
>       scalars(n.args);
>     }
>     if (!n.resources.empty()) {
>       j.key("resources").begin_array();
>       for (const ResourceId& r : n.resources) {
>         j.text(hex_of(r));
>       }
>       j.end_array();
>     }
>     if (n.suppressed) {
>       j.key("suppressed").flag(true);
>     }
>     j.end_object();
>   }
>   j.end_array();
>   if (!fs.datums.empty()) {
>     j.key("datums").begin_array();
>     for (const Datum& d : fs.datums) {
>       j.begin_object(true);
>       j.key("id").count(d.id.v);
>       j.key("kind").text(datum_name(d.kind));
>       if (!d.name.empty()) {
>         j.key("name").text(d.name);
>       }
>       j.key("args");
>       scalars(d.args);
>       j.end_object();
>     }
>     j.end_array();
>   }
>   if (!fs.list.empty()) {
>     j.key("features").begin_array();
>     for (const Feature& f : fs.list) {
>       j.begin_object(true);
>       j.key("id").count(f.id.v);
>       j.key("kind").text(f.kind);
>       if (!f.name.empty()) {
>         j.key("name").text(f.name);
>       }
>       if (!f.makers.empty()) {
>         j.key("makers").begin_array();
>         for (const NodeId maker : f.makers) {
>           j.count(maker.v);
>         }
>         j.end_array();
>       }
>       if (!f.faces.empty()) {
>         j.key("faces").begin_array();
>         for (const FaceName& n : f.faces) {
>           j.begin_object();
>           j.key("role").text(n.role);
>           if (n.number != 1) {
>             j.key("number").count(n.number);
>           }
>           j.key("node").count(n.origin.node.v);
>           j.key("face").count(n.origin.face);
>           j.end_object();
>         }
>         j.end_array();
>       }
>       if (!f.inputs.empty()) {
>         j.key("inputs").begin_array();
>         for (const FaceRef& r : f.inputs) {
>           j.begin_object();
>           j.key("feature").count(r.feature.v);
>           j.key("role").text(r.role);
>           if (r.number != 1) {
>             j.key("number").count(r.number);
>           }
>           j.end_object();
>         }
>         j.end_array();
>       }
>       if (!f.relations.empty()) {
>         j.key("relations").begin_array();
>         for (const Relation& r : f.relations) {
>           j.begin_object();
>           j.key("kind").text(relation_name(r.kind));
>           j.key("to").count(r.to.v);
>           j.end_object();
>         }
>         j.end_array();
>       }
>       if (!f.note.empty()) {
>         j.key("note").text(f.note);
>       }
>       if (f.suppressed) {
>         j.key("suppressed").flag(true);
>       }
>       j.end_object();
>     }
>     j.end_array();
>   }
>   j.end_object();
>   return j.take();
> }
>
> bool from_json(std::string_view text, Shape& out, Diagnostics& found) {
>   JsonValue doc;
>   JsonError error;
>   if (!parse_json(text, doc, error)) {
>     found.add(Severity::Error, "shape.syntax", SourceRef{}, error.line,
>               "this is not JSON: at line " + std::to_string(error.line) + ", column " +
>                   std::to_string(error.column) + ": " + error.message,
>               "The shape is not loaded.");
>     return false;
>   }
>   return Reader(found).read(doc, out);
> }
>
> bool looks_like_shape(std::string_view text) {
>   if (text.substr(0, 3) == "\xEF\xBB\xBF") {
>     text.remove_prefix(3);
>   }
>   for (const char c : text) {
>     if (c != ' ' && c != '\t' && c != '\r' && c != '\n') {
>       return c == '{';
>     }
>   }
>   return false;
> }
>
> }  // namespace fg::graph
> ```
<!-- context:end -->

## Connections
- [[Array_15]] - `imports` [EXTRACTED]
- [[Reader_2]] - `contains` [EXTRACTED]
- [[algorithm]] - `imports` [EXTRACTED]
- [[from_json()]] - `contains` [EXTRACTED]
- [[hex_of()]] - `contains` [EXTRACTED]
- [[hex_to()]] - `contains` [EXTRACTED]
- [[json.h]] - `imports` [EXTRACTED]
- [[json_value.h]] - `imports` [EXTRACTED]
- [[known_kinds()]] - `contains` [EXTRACTED]
- [[looks_like_shape()]] - `contains` [EXTRACTED]
- [[shape.h]] - `imports` [EXTRACTED]
- [[to_json()_1]] - `contains` [EXTRACTED]
- [[type_name()]] - `contains` [EXTRACTED]
- [[utility]] - `imports` [EXTRACTED]
- [[vector_167]] - `imports` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_344
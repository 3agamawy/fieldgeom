---
source_file: "src/graph/shape.cpp"
type: "code"
community: "Community 43"
location: "L1"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_43
---

# shape.cpp

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

File [src/graph/shape.cpp](vscode://file/C:/Users/3agamawy/fieldgeom/src/graph/shape.cpp) · 473 lines

Recent commits:

- 2026-12-05 · `bd78b52` · graph: the shape file, a graph saved as JSON and read back strictly

Opening comment:

```cpp
// Sign convention: NEGATIVE inside (union = min). Units: millimetres.
```

> [!abstract]- Full source (473 lines)
> ```cpp
> // Sign convention: NEGATIVE inside (union = min). Units: millimetres.
> #include "fieldgeom/graph/shape.h"
>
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
>     if (doc.type != Type::Object || doc.get("fieldgeom_shape") == nullptr) {
>       fail("shape.not_a_shape", doc.line,
>            "this JSON document is not a shape: it has no \"fieldgeom_shape\" member");
>       return false;
>     }
>     const JsonValue& version = *doc.get("fieldgeom_shape");
>     if (version.type != Type::Number || !version.is_count || version.count == 0) {
>       fail("shape.version", version.line,
>            "\"fieldgeom_shape\" must be the version of the layout, a whole number from 1");
>       return false;
>     }
>     if (version.count > kShapeVersion) {
>       fail("shape.version", version.line,
>            "the file has layout version " + std::to_string(version.count) +
>                ", and this program reads up to version " + std::to_string(kShapeVersion));
>       return false;
>     }
>     known(doc, "the file", {"fieldgeom_shape", "units", "root", "next_ids", "params", "nodes"});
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
>     std::uint64_t next_node = nodes.empty() ? 1 : nodes.back().id.v + 1;
>     std::uint64_t next_param = params.empty() ? 1 : params.back().id.v + 1;
>     if (const JsonValue* next = member(doc, "the file", "next_ids", Type::Array, false)) {
>       std::uint64_t n = 0;
>       std::uint64_t p = 0;
>       if (next->items.size() != 2 || !id(next->items[0], "\"next_ids\"", n) ||
>           !id(next->items[1], "\"next_ids\"", p)) {
>         fail("shape.value", next->line,
>              "\"next_ids\" must be two whole numbers: the next node id and the next parameter id");
>       } else if (n < next_node || p < next_param) {
>         fail("shape.ids", next->line,
>              "\"next_ids\" names an id that is already in use: ids are never given out twice");
>       } else {
>         next_node = n;
>         next_param = p;
>       }
>     }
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
>     const std::vector<Diagnostic> wrong = shape.graph.validate(shape.root);
>     for (const Diagnostic& d : wrong) {
>       found_.add(d);
>       ok_ = ok_ && d.severity != Severity::Error;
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
>       for (const JsonValue& arg : args->items) {
>         if (arg.type == Type::Number) {
>           n.args.emplace_back(arg.number);
>           continue;
>         }
>         std::uint64_t to = 0;
>         if (arg.type == Type::Object && arg.members.size() == 1 && arg.get("param") != nullptr &&
>             id(*arg.get("param"), "a parameter used by " + who, to)) {
>           n.args.emplace_back(ParamId{to});
>           continue;
>         }
>         fail("shape.value", arg.line,
>              "a number of " + who + " must be a number or {\"param\": id}, but is " +
>                  type_name(arg.type));
>         good = false;
>       }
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
>   j.key("fieldgeom_shape").count(kShapeVersion);
>   j.key("units").text("mm");
>   j.key("root").count(shape.root.v);
>   const std::uint64_t node_after = g.nodes().empty() ? 1 : g.nodes().back().id.v + 1;
>   const std::uint64_t param_after = g.params().empty() ? 1 : g.params().back().id.v + 1;
>   if (g.next_node_id() != node_after || g.next_param_id() != param_after) {
>     j.key("next_ids").begin_array(true);
>     j.count(g.next_node_id()).count(g.next_param_id());
>     j.end_array();
>   }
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
>       j.key("args").begin_array();
>       for (const Scalar& s : n.args) {
>         if (const double* number = std::get_if<double>(&s)) {
>           j.exact(*number);
>         } else {
>           j.begin_object();
>           j.key("param").count(std::get<ParamId>(s).v);
>           j.end_object();
>         }
>       }
>       j.end_array();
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
- [[Reader_1]] - `contains` [EXTRACTED]
- [[array_6]] - `imports` [EXTRACTED]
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
- [[vector_56]] - `imports` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_43
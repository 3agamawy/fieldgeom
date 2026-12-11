---
source_file: "src/graph/shape.cpp"
type: "code"
community: "Community 18"
location: "L76"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_18
---

# Reader

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[shape.cpp]] · [src/graph/shape.cpp:76](vscode://file/C:/Users/3agamawy/fieldgeom/src/graph/shape.cpp:76)

```cpp
// Reads the document into nodes and parameters, collecting every fault it can name.
class Reader {
 public:
  explicit Reader(Diagnostics& found) : found_(found) {}

  bool read(const JsonValue& doc, Shape& out) {
    // "fieldgeom_shape" is the earlier spelling of "schema_version": read, and never written.
    const JsonValue* now = doc.type == Type::Object ? doc.get("schema_version") : nullptr;
    const JsonValue* earlier = doc.type == Type::Object ? doc.get("fieldgeom_shape") : nullptr;
    if (now == nullptr && earlier == nullptr) {
      fail("shape.not_a_shape", doc.line,
           "this JSON document is not a shape: it has no \"schema_version\" member");
      return false;
    }
    if (now != nullptr && earlier != nullptr) {
      fail("shape.version", earlier->line,
           "the file states its version twice, as \"schema_version\" and under the earlier name "
           "\"fieldgeom_shape\": only one of them may be there");
      return false;
    }
    const JsonValue& version = now != nullptr ? *now : *earlier;
    if (version.type != Type::Number || !version.is_count || version.count == 0) {
      fail("shape.version", version.line,
           std::string("\"") + (now != nullptr ? "schema_version" : "fieldgeom_shape") +
               "\" must be the version of the layout, a whole number from 1");
      return false;
    }
    if (version.count != kShapeVersion) {
      fail("shape.version", version.line,
           "the file has layout version " + std::to_string(version.count) +
               ", and this program reads version " + std::to_string(kShapeVersion));
      return false;
    }
    // Names that version 1 holds back for what is to come (docs/specs/SHAPE_FORMAT.md).
    for (const char* held : {"profiles", "revolves"}) {
      if (const JsonValue* v = doc.get(held)) {
        fail("shape.reserved", v->line,
             std::string("the file has a member \"") + held +
                 "\", which is reserved: it is a name of version 1 that no file may use yet");
      }
    }
    known(doc, "the file",
          {"schema_version", "fieldgeom_shape", "units", "root", "next_ids", "params", "nodes",
           "datums", "features", "profiles", "revolves"});
    if (const JsonValue* units = doc.get("units")) {
      if (units->type != Type::String || units->text != "mm") {
        fail("shape.units", units->line, "\"units\" must be \"mm\": a shape is in millimetres");
      }
    }

    std::vector<Param> params;
    if (const JsonValue* list = member(doc, "the file", "params", Type::Array, false)) {
      for (const JsonValue& item : list->items) {
        param(item, params);
      }
    }
    std::vector<Node> nodes;
    if (const JsonValue* list = member(doc, "the file", "nodes", Type::Array, true)) {
      for (const JsonValue& item : list->items) {
        node(item, nodes);
      }
    }
    std::uint64_t root = 0;
    const JsonValue* root_at = member(doc, "the file", "root", Type::Number, true);
    if (root_at != nullptr && !id(*root_at, "\"root\"", root)) {
      root_at = nullptr;
    }
    Features features;
    if (const JsonValue* list = member(doc, "the file", "datums", Type::Array, false)) {
      for (const JsonValue& item : list->items) {
        datum(item, features.datums);
      }
    }
    if (const JsonValue* list = member(doc, "the file", "features", Type::Array, false)) {
      for (const JsonValue& item : list->items) {
        feature(item, features.list);
      }
    }
    // The next id of each kind: the one after the last in the file, unless the file says more.
    std::uint64_t next[4] = {nodes.empty() ? 1 : nodes.back().id.v + 1,
```
*… 321 more lines: [src/graph/shape.cpp:75-475](vscode://file/C:/Users/3agamawy/fieldgeom/src/graph/shape.cpp:75)*
<!-- context:end -->

## Connections
- [[dot-Reader()]] - `method` [EXTRACTED]
- [[dot-datum()]] - `method` [EXTRACTED]
- [[dot-fail()_1]] - `method` [EXTRACTED]
- [[dot-feature()]] - `method` [EXTRACTED]
- [[dot-id()]] - `method` [EXTRACTED]
- [[dot-known()_1]] - `method` [EXTRACTED]
- [[dot-member()]] - `method` [EXTRACTED]
- [[dot-node()]] - `method` [EXTRACTED]
- [[dot-param()]] - `method` [EXTRACTED]
- [[dot-read()_2]] - `method` [EXTRACTED]
- [[dot-scalars()]] - `method` [EXTRACTED]
- [[dot-small()]] - `method` [EXTRACTED]
- [[Diagnostics]] - `references` [EXTRACTED]
- [[H3 the shape reader refuses everything it does not know, with a diagnostic code for each fault; nothing of a refused file is used]] - `rationale_for` [INFERRED]
- [[L1 features, face names and datums are records beside the graph and are stored in the shape file; the file version stays 1]] - `rationale_for` [INFERRED]
- [[node_lines_]] - `defines` [EXTRACTED]
- [[ok_]] - `defines` [EXTRACTED]
- [[shape.cpp]] - `contains` [EXTRACTED]
- [[uint32_t_27]] - `references` [EXTRACTED]
- [[vector_41]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_18
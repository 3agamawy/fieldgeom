---
source_file: "src/graph/shape.cpp"
type: "code"
community: "Community 18"
location: "L80"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_18
---

# .read()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[shape.cpp]] · [src/graph/shape.cpp:80](vscode://file/C:/Users/3agamawy/fieldgeom/src/graph/shape.cpp:80)

```cpp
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
                             params.empty() ? 1 : params.back().id.v + 1,
                             features.list.empty() ? 1 : features.list.back().id.v + 1,
                             features.datums.empty() ? 1 : features.datums.back().id.v + 1};
    if (const JsonValue* stated = member(doc, "the file", "next_ids", Type::Array, false)) {
      const std::size_t count = stated->items.size();
```
*… 98 more lines: [src/graph/shape.cpp:80-257](vscode://file/C:/Users/3agamawy/fieldgeom/src/graph/shape.cpp:80)*
<!-- context:end -->

## Connections
- [[dot-datum()]] - `calls` [EXTRACTED]
- [[dot-fail()_1]] - `calls` [EXTRACTED]
- [[dot-feature()]] - `calls` [EXTRACTED]
- [[dot-known()_1]] - `calls` [EXTRACTED]
- [[dot-member()]] - `calls` [EXTRACTED]
- [[dot-node()]] - `calls` [EXTRACTED]
- [[dot-param()]] - `calls` [EXTRACTED]
- [[dot-validate()]] - `calls` [INFERRED]
- [[Graph]] - `references` [INFERRED]
- [[Graphrestore()]] - `calls` [EXTRACTED]
- [[JsonValue]] - `references` [EXTRACTED]
- [[Reader_2]] - `method` [EXTRACTED]
- [[Shape_10]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_18
---
source_file: "src/graph/shape.cpp"
type: "code"
community: "STEP Attribute Names"
location: "L75"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/STEP_Attribute_Names
---

# Reader

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[shape.cpp]] · [src/graph/shape.cpp:75](vscode://file/C:/Users/3agamawy/fieldgeom/src/graph/shape.cpp:75)

```cpp
// Reads the document into nodes and parameters, collecting every fault it can name.
class Reader {
 public:
  explicit Reader(Diagnostics& found) : found_(found) {}

  bool read(const JsonValue& doc, Shape& out) {
    if (doc.type != Type::Object || doc.get("fieldgeom_shape") == nullptr) {
      fail("shape.not_a_shape", doc.line,
           "this JSON document is not a shape: it has no \"fieldgeom_shape\" member");
      return false;
    }
    const JsonValue& version = *doc.get("fieldgeom_shape");
    if (version.type != Type::Number || !version.is_count || version.count == 0) {
      fail("shape.version", version.line,
           "\"fieldgeom_shape\" must be the version of the layout, a whole number from 1");
      return false;
    }
    if (version.count > kShapeVersion) {
      fail("shape.version", version.line,
           "the file has layout version " + std::to_string(version.count) +
               ", and this program reads up to version " + std::to_string(kShapeVersion));
      return false;
    }
    known(
        doc, "the file",
        {"fieldgeom_shape", "units", "root", "next_ids", "params", "nodes", "datums", "features"});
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
      std::uint64_t given[4] = {next[0], next[1], next[2], next[3]};
      bool whole = count == 2 || count == 4;
      for (std::size_t i = 0; whole && i < count; ++i) {
        whole = id(stated->items[i], "\"next_ids\"", given[i]);
      }
      if (!whole) {
        fail("shape.value", stated->line,
             "\"next_ids\" must be two or four whole numbers: the next id of a node and of a "
             "parameter, then of a feature and of a datum");
      } else if (given[0] < next[0] || given[1] < next[1] || given[2] < next[2] ||
                 given[3] < next[3]) {
        fail("shape.ids", stated->line,
             "\"next_ids\" names an id that is already in use: ids are never given out twice");
```
*… 321 more lines: [src/graph/shape.cpp:74-474](vscode://file/C:/Users/3agamawy/fieldgeom/src/graph/shape.cpp:74)*
<!-- context:end -->

## Connections
- [[dot-Reader()]] - `method` [EXTRACTED]
- [[dot-datum()]] - `method` [EXTRACTED]
- [[dot-fail()_1]] - `method` [EXTRACTED]
- [[dot-feature()]] - `method` [EXTRACTED]
- [[dot-id()]] - `method` [EXTRACTED]
- [[dot-known()]] - `method` [EXTRACTED]
- [[dot-member()]] - `method` [EXTRACTED]
- [[dot-node()]] - `method` [EXTRACTED]
- [[dot-param()]] - `method` [EXTRACTED]
- [[dot-read()]] - `method` [EXTRACTED]
- [[dot-scalars()]] - `method` [EXTRACTED]
- [[dot-small()]] - `method` [EXTRACTED]
- [[Diagnostics]] - `references` [EXTRACTED]
- [[H3 the shape reader refuses everything it does not know, with a diagnostic code for each fault; nothing of a refused file is used]] - `rationale_for` [INFERRED]
- [[L1 features, face names and datums are records beside the graph and are stored in the shape file; the file version stays 1]] - `rationale_for` [INFERRED]
- [[node_lines_]] - `defines` [EXTRACTED]
- [[ok_]] - `defines` [EXTRACTED]
- [[shape.cpp]] - `contains` [EXTRACTED]
- [[uint32_t_2]] - `references` [EXTRACTED]
- [[vector_1]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/STEP_Attribute_Names
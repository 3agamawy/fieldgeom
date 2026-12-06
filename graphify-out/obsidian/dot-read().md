---
source_file: "src/graph/shape.cpp"
type: "code"
community: "Community 43"
location: "L79"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_43
---

# .read()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[shape.cpp]] · [src/graph/shape.cpp:79](vscode://file/C:/Users/3agamawy/fieldgeom/src/graph/shape.cpp:79)

```cpp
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
    known(doc, "the file", {"fieldgeom_shape", "units", "root", "next_ids", "params", "nodes"});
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
    std::uint64_t next_node = nodes.empty() ? 1 : nodes.back().id.v + 1;
    std::uint64_t next_param = params.empty() ? 1 : params.back().id.v + 1;
    if (const JsonValue* next = member(doc, "the file", "next_ids", Type::Array, false)) {
      std::uint64_t n = 0;
      std::uint64_t p = 0;
      if (next->items.size() != 2 || !id(next->items[0], "\"next_ids\"", n) ||
          !id(next->items[1], "\"next_ids\"", p)) {
        fail("shape.value", next->line,
             "\"next_ids\" must be two whole numbers: the next node id and the next parameter id");
      } else if (n < next_node || p < next_param) {
        fail("shape.ids", next->line,
             "\"next_ids\" names an id that is already in use: ids are never given out twice");
      } else {
        next_node = n;
        next_param = p;
      }
    }
    if (!ok_) {
      return false;
    }

    // Every reference must lead somewhere: a file is never half understood.
    const auto has_node = [&](std::uint64_t want) {
      for (const Node& n : nodes) {
        if (n.id.v == want) {
          return true;
        }
      }
      return false;
    };
    const auto has_param = [&](std::uint64_t want) {
      for (const Param& p : params) {
        if (p.id.v == want) {
          return true;
        }
      }
      return false;
    };
```
*… 43 more lines: [src/graph/shape.cpp:79-201](vscode://file/C:/Users/3agamawy/fieldgeom/src/graph/shape.cpp:79)*
<!-- context:end -->

## Connections
- [[dot-fail()_1]] - `calls` [EXTRACTED]
- [[dot-known()]] - `calls` [EXTRACTED]
- [[dot-member()]] - `calls` [EXTRACTED]
- [[dot-node()]] - `calls` [EXTRACTED]
- [[dot-param()]] - `calls` [EXTRACTED]
- [[Graph]] - `references` [EXTRACTED]
- [[JsonValue]] - `references` [EXTRACTED]
- [[Reader_1]] - `method` [EXTRACTED]
- [[Shape_9]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_43
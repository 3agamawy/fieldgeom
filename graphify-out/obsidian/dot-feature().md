---
source_file: "src/graph/shape.cpp"
type: "code"
community: "STEP Attribute Names"
location: "L463"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/STEP_Attribute_Names
---

# .feature()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[shape.cpp]] · [src/graph/shape.cpp:463](vscode://file/C:/Users/3agamawy/fieldgeom/src/graph/shape.cpp:463)

```cpp
  void feature(const JsonValue& item, std::vector<Feature>& features) {
    if (item.type != Type::Object) {
      fail("shape.value", item.line, "a feature must be an object");
      return;
    }
    known(item, "a feature",
          {"id", "kind", "name", "makers", "faces", "inputs", "relations", "note", "suppressed"});
    Feature f;
    const JsonValue* at = member(item, "a feature", "id", Type::Number, true);
    if (at == nullptr || !id(*at, "the \"id\" of a feature", f.id.v)) {
      return;
    }
    const std::string who = "feature #" + std::to_string(f.id.v);
    if (!features.empty() && f.id.v <= features.back().id.v) {
      fail("shape.ids", at->line,
           who + " comes after #" + std::to_string(features.back().id.v) +
               ": features are listed by increasing id, each id once");
      return;
    }
    bool good = true;
    if (const JsonValue* kind = member(item, who, "kind", Type::String, true)) {
      f.kind = kind->text;  // whether the catalogue has it is checked with the other records
    } else {
      good = false;
    }
    if (const JsonValue* name = member(item, who, "name", Type::String, false)) {
      f.name = name->text;
    }
    if (const JsonValue* makers = member(item, who, "makers", Type::Array, false)) {
      for (const JsonValue& maker : makers->items) {
        std::uint64_t to = 0;
        if (id(maker, "a maker of " + who, to)) {
          f.makers.push_back(NodeId{to});
        } else {
          good = false;
        }
      }
    }
    if (const JsonValue* faces = member(item, who, "faces", Type::Array, false)) {
      for (const JsonValue& face : faces->items) {
        FaceName n;
        if (face.type != Type::Object) {
          fail("shape.value", face.line, "a face of " + who + " must be an object");
          good = false;
          continue;
        }
        known(face, "a face of " + who, {"role", "number", "node", "face"});
        const JsonValue* role = member(face, "a face of " + who, "role", Type::String, true);
        const JsonValue* node = member(face, "a face of " + who, "node", Type::Number, true);
        const JsonValue* index = member(face, "a face of " + who, "face", Type::Number, true);
        const JsonValue* number = member(face, "a face of " + who, "number", Type::Number, false);
        if (role == nullptr || node == nullptr || index == nullptr ||
            !id(*node, "the node of a face of " + who, n.origin.node.v) ||
            !small(*index, "the face number of a face of " + who, n.origin.face) ||
            (number != nullptr && !small(*number, "the number of a face of " + who, n.number))) {
          good = false;
          continue;
        }
        n.role = role->text;
        f.faces.push_back(std::move(n));
      }
    }
    if (const JsonValue* inputs = member(item, who, "inputs", Type::Array, false)) {
      for (const JsonValue& input : inputs->items) {
        FaceRef r;
        if (input.type != Type::Object) {
          fail("shape.value", input.line, "an input of " + who + " must be an object");
          good = false;
          continue;
        }
        known(input, "an input of " + who, {"feature", "role", "number"});
        const JsonValue* to = member(input, "an input of " + who, "feature", Type::Number, true);
        const JsonValue* role = member(input, "an input of " + who, "role", Type::String, true);
        const JsonValue* number =
            member(input, "an input of " + who, "number", Type::Number, false);
        if (to == nullptr || role == nullptr ||
            !id(*to, "the feature of an input of " + who, r.feature.v) ||
            (number != nullptr && !small(*number, "the number of an input of " + who, r.number))) {
          good = false;
          continue;
```
*… 50 more lines: [src/graph/shape.cpp:463-592](vscode://file/C:/Users/3agamawy/fieldgeom/src/graph/shape.cpp:463)*
<!-- context:end -->

## Connections
- [[dot-fail()_1]] - `calls` [EXTRACTED]
- [[dot-known()]] - `calls` [EXTRACTED]
- [[dot-member()]] - `calls` [EXTRACTED]
- [[dot-read()]] - `calls` [EXTRACTED]
- [[dot-small()]] - `calls` [EXTRACTED]
- [[Feature]] - `references` [EXTRACTED]
- [[JsonValue]] - `references` [EXTRACTED]
- [[Reader_1]] - `method` [EXTRACTED]
- [[relation_name()]] - `calls` [INFERRED]
- [[vector_1]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/STEP_Attribute_Names
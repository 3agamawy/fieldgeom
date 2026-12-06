---
source_file: "src/graph/shape.cpp"
type: "code"
community: "Community 43"
location: "L284"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_43
---

# .node()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[shape.cpp]] · [src/graph/shape.cpp:284](vscode://file/C:/Users/3agamawy/fieldgeom/src/graph/shape.cpp:284)

```cpp
  void node(const JsonValue& item, std::vector<Node>& nodes) {
    if (item.type != Type::Object) {
      fail("shape.value", item.line, "a node must be an object");
      return;
    }
    known(item, "a node", {"id", "kind", "name", "inputs", "args", "resources", "suppressed"});
    Node n;
    const JsonValue* at = member(item, "a node", "id", Type::Number, true);
    if (at == nullptr || !id(*at, "the \"id\" of a node", n.id.v)) {
      return;
    }
    const std::string who = "node #" + std::to_string(n.id.v);
    if (!nodes.empty() && n.id.v <= nodes.back().id.v) {
      fail("shape.ids", at->line,
           who + " comes after #" + std::to_string(nodes.back().id.v) +
               ": nodes are listed by increasing id, each id once");
      return;
    }
    bool good = true;
    if (const JsonValue* kind = member(item, who, "kind", Type::String, true)) {
      bool found = false;
      for (int i = 0; i < kKindCount && !found; ++i) {
        if (kind_name(static_cast<Kind>(i)) == kind->text) {
          n.kind = static_cast<Kind>(i);
          found = true;
        }
      }
      if (!found) {
        fail("shape.kind", kind->line,
             who + " is of kind \"" + kind->text +
                 "\", which is no kind of node (the kinds: " + known_kinds() + ")");
        good = false;
      }
    } else {
      good = false;
    }
    if (const JsonValue* name = member(item, who, "name", Type::String, false)) {
      n.name = name->text;
    }
    if (const JsonValue* inputs = member(item, who, "inputs", Type::Array, false)) {
      for (const JsonValue& input : inputs->items) {
        std::uint64_t to = 0;
        if (id(input, "an input of " + who, to)) {
          n.inputs.push_back(NodeId{to});
        } else {
          good = false;
        }
      }
    }
    if (const JsonValue* args = member(item, who, "args", Type::Array, false)) {
      for (const JsonValue& arg : args->items) {
        if (arg.type == Type::Number) {
          n.args.emplace_back(arg.number);
          continue;
        }
        std::uint64_t to = 0;
        if (arg.type == Type::Object && arg.members.size() == 1 && arg.get("param") != nullptr &&
            id(*arg.get("param"), "a parameter used by " + who, to)) {
          n.args.emplace_back(ParamId{to});
          continue;
        }
        fail("shape.value", arg.line,
             "a number of " + who + " must be a number or {\"param\": id}, but is " +
                 type_name(arg.type));
        good = false;
      }
    }
    if (const JsonValue* resources = member(item, who, "resources", Type::Array, false)) {
      for (const JsonValue& r : resources->items) {
        ResourceId to;
        if (r.type == Type::String && hex_to(r.text, to)) {
          n.resources.push_back(to);
        } else {
          fail("shape.value", r.line,
               "a resource of " + who +
                   " must be a content id: 64 hexadecimal digits, a to f small");
          good = false;
        }
      }
    }
```
*… 8 more lines: [src/graph/shape.cpp:284-371](vscode://file/C:/Users/3agamawy/fieldgeom/src/graph/shape.cpp:284)*
<!-- context:end -->

## Connections
- [[dot-fail()_1]] - `calls` [EXTRACTED]
- [[dot-known()]] - `calls` [EXTRACTED]
- [[dot-member()]] - `calls` [EXTRACTED]
- [[dot-read()]] - `calls` [EXTRACTED]
- [[JsonValue]] - `references` [EXTRACTED]
- [[Node_10]] - `references` [EXTRACTED]
- [[Reader_1]] - `method` [EXTRACTED]
- [[hex_to()]] - `calls` [EXTRACTED]
- [[kind_name()]] - `calls` [INFERRED]
- [[known_kinds()]] - `calls` [EXTRACTED]
- [[type_name()]] - `calls` [EXTRACTED]
- [[vector_39]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_43
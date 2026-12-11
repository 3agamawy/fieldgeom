---
source_file: "src/graph/history.cpp"
type: "code"
community: "Community 255"
location: "L132"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_255
---

# apply()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[history.cpp]] · [src/graph/history.cpp:132](vscode://file/C:/Users/3agamawy/fieldgeom/src/graph/history.cpp:132)

```cpp
bool apply(Shape& shape, std::span<const Command> commands, Diagnostics& found) {
  Shape next = shape;
  std::size_t number = 0;
  for (const Command& command : commands) {
    ++number;
    const std::string why = std::visit(Apply{next}, command);
    if (!why.empty()) {
      found.add(
          Severity::Error, "edit.refused", SourceRef{}, 0,
          "command " + std::to_string(number) + " (" + std::string(type_of(command)) + "): " + why,
          "Nothing was changed.");
      return false;
    }
  }
  // An edit must leave a shape that can be built, and records that are in order.
  bool ok = true;
  std::vector<Diagnostic> wrong = next.graph.validate(next.root);
  const std::vector<Diagnostic> records = validate(next.features, next.graph);
  wrong.insert(wrong.end(), records.begin(), records.end());
  for (Diagnostic& d : wrong) {
    if (d.severity == Severity::Error) {
      ok = false;
      d.effect = "Nothing was changed.";
    }
    found.add(std::move(d));
  }
  if (!ok) {
    return false;
  }
  shape = std::move(next);
  return true;
}
```
<!-- context:end -->

## Connections
- [[Command]] - `references` [EXTRACTED]
- [[Diagnostics]] - `references` [EXTRACTED]
- [[Graph]] - `references` [INFERRED]
- [[Historyapply()]] - `calls` [EXTRACTED]
- [[Shape_15]] - `references` [EXTRACTED]
- [[history.cpp]] - `contains` [EXTRACTED]
- [[span_18]] - `references` [EXTRACTED]
- [[type_of()]] - `calls` [EXTRACTED]
- [[validate()]] - `calls` [INFERRED]

#graphify/code #graphify/EXTRACTED #community/Community_255
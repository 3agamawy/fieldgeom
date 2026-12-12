---
source_file: "src/graph/shape.cpp"
type: "code"
community: "Community 18"
location: "L792"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_18
---

# from_json()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[shape.cpp]] · [src/graph/shape.cpp:792](vscode://file/C:/Users/3agamawy/fieldgeom/src/graph/shape.cpp:792)

```cpp
bool from_json(std::string_view text, Shape& out, Diagnostics& found) {
  JsonValue doc;
  JsonError error;
  if (!parse_json(text, doc, error)) {
    found.add(Severity::Error, "shape.syntax", SourceRef{}, error.line,
              "this is not JSON: at line " + std::to_string(error.line) + ", column " +
                  std::to_string(error.column) + ": " + error.message,
              "The shape is not loaded.");
    return false;
  }
  return Reader(found).read(doc, out);
}
```
<!-- context:end -->

## Connections
- [[dot-Reader()]] - `calls` [EXTRACTED]
- [[Diagnostics]] - `references` [EXTRACTED]
- [[H3 the shape reader refuses everything it does not know, with a diagnostic code for each fault; nothing of a refused file is used]] - `rationale_for` [INFERRED]
- [[Shape_10]] - `references` [EXTRACTED]
- [[parse_json()]] - `calls` [INFERRED]
- [[shape.cpp]] - `contains` [EXTRACTED]
- [[string_view_11]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_18
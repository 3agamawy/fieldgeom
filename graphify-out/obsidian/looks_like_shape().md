---
source_file: "src/graph/shape.cpp"
type: "code"
community: "STEP Attribute Names"
location: "L771"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/STEP_Attribute_Names
---

# looks_like_shape()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[shape.cpp]] · [src/graph/shape.cpp:771](vscode://file/C:/Users/3agamawy/fieldgeom/src/graph/shape.cpp:771)

```cpp
bool looks_like_shape(std::string_view text) {
  if (text.substr(0, 3) == "\xEF\xBB\xBF") {
    text.remove_prefix(3);
  }
  for (const char c : text) {
    if (c != ' ' && c != '\t' && c != '\r' && c != '\n') {
      return c == '{';
    }
  }
  return false;
}
```
<!-- context:end -->

## Connections
- [[H5 a shape file is told by its content (it starts with a brace), not by its name]] - `rationale_for` [INFERRED]
- [[shape.cpp]] - `contains` [EXTRACTED]
- [[string_view_1]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/STEP_Attribute_Names
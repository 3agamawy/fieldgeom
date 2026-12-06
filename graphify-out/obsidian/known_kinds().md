---
source_file: "src/graph/shape.cpp"
type: "code"
community: "STEP Attribute Names"
location: "L65"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/STEP_Attribute_Names
---

# known_kinds()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[shape.cpp]] · [src/graph/shape.cpp:65](vscode://file/C:/Users/3agamawy/fieldgeom/src/graph/shape.cpp:65)

```cpp
std::string known_kinds() {
  std::string out;
  for (int i = 0; i < kKindCount; ++i) {
    out += (i == 0 ? "" : ", ");
    out += kind_name(static_cast<Kind>(i));
  }
  return out;
}
```
<!-- context:end -->

## Connections
- [[dot-node()]] - `calls` [EXTRACTED]
- [[kind_name()]] - `calls` [INFERRED]
- [[shape.cpp]] - `contains` [EXTRACTED]
- [[string_2]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/STEP_Attribute_Names
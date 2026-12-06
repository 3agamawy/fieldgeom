---
source_file: "src/core/json_value.cpp"
type: "code"
community: "STEP Attribute Names"
location: "L57"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/STEP_Attribute_Names
---

# .more()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[json_value.cpp]] · [src/core/json_value.cpp:57](vscode://file/C:/Users/3agamawy/fieldgeom/src/core/json_value.cpp:57)

```cpp
  bool more() const { return at_ < text_.size(); }
```
<!-- context:end -->

## Connections
- [[dot-array()]] - `calls` [EXTRACTED]
- [[dot-number()_2]] - `calls` [EXTRACTED]
- [[dot-object()]] - `calls` [EXTRACTED]
- [[dot-skip_space()_1]] - `calls` [EXTRACTED]
- [[dot-string()]] - `calls` [EXTRACTED]
- [[dot-value()_1]] - `calls` [EXTRACTED]
- [[Parser]] - `method` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/STEP_Attribute_Names
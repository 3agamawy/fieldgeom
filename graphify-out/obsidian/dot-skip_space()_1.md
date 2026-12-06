---
source_file: "src/core/json_value.cpp"
type: "code"
community: "STEP Attribute Names"
location: "L60"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/STEP_Attribute_Names
---

# .skip_space()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[json_value.cpp]] · [src/core/json_value.cpp:60](vscode://file/C:/Users/3agamawy/fieldgeom/src/core/json_value.cpp:60)

```cpp
  void skip_space() {
    while (more()) {
      const char c = peek();
      if (c == '\n') {
        ++line_;
        line_start_ = at_ + 1;
      } else if (c != ' ' && c != '\t' && c != '\r') {
        return;
      }
      ++at_;
    }
  }
```
<!-- context:end -->

## Connections
- [[dot-array()]] - `calls` [EXTRACTED]
- [[dot-document()]] - `calls` [EXTRACTED]
- [[dot-more()]] - `calls` [EXTRACTED]
- [[dot-object()]] - `calls` [EXTRACTED]
- [[dot-peek()_1]] - `calls` [EXTRACTED]
- [[Parser]] - `method` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/STEP_Attribute_Names
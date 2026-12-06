---
source_file: "src/step/part21.cpp"
type: "code"
community: "STEP Attribute Names"
location: "L44"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/STEP_Attribute_Names
---

# .operator()()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[part21.cpp]] · [src/step/part21.cpp:44](vscode://file/C:/Users/3agamawy/fieldgeom/src/step/part21.cpp:44)

```cpp
  bool operator()(std::string_view a, std::string_view b) const noexcept { return a == b; }
```
<!-- context:end -->

## Connections
- [[NameEq]] - `method` [EXTRACTED]
- [[string_view_2]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/STEP_Attribute_Names
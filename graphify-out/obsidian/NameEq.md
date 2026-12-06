---
source_file: "src/step/part21.cpp"
type: "code"
community: "STEP Attribute Names"
location: "L42"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/STEP_Attribute_Names
---

# NameEq

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[part21.cpp]] · [src/step/part21.cpp:42](vscode://file/C:/Users/3agamawy/fieldgeom/src/step/part21.cpp:42)

```cpp
struct NameEq {
  using is_transparent = void;
  bool operator()(std::string_view a, std::string_view b) const noexcept { return a == b; }
};
```
<!-- context:end -->

## Connections
- [[dot-operator()()_3]] - `method` [EXTRACTED]
- [[Parser_1]] - `references` [EXTRACTED]
- [[part21.cpp]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/STEP_Attribute_Names
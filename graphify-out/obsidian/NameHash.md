---
source_file: "src/step/part21.cpp"
type: "code"
community: "STEP Attribute Names"
location: "L36"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/STEP_Attribute_Names
---

# NameHash

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[part21.cpp]] · [src/step/part21.cpp:36](vscode://file/C:/Users/3agamawy/fieldgeom/src/step/part21.cpp:36)

```cpp
struct NameHash {
  using is_transparent = void;
  std::size_t operator()(std::string_view s) const noexcept {
    return std::hash<std::string_view>{}(s);
  }
};
```
<!-- context:end -->

## Connections
- [[dot-operator()()_2]] - `method` [EXTRACTED]
- [[Parser_1]] - `references` [EXTRACTED]
- [[part21.cpp]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/STEP_Attribute_Names
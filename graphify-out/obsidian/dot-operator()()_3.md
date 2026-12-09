---
source_file: "src/step/part21.cpp"
type: "code"
community: "Community 44"
location: "L38"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_44
---

# .operator()()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[part21.cpp]] · [src/step/part21.cpp:38](vscode://file/C:/Users/3agamawy/fieldgeom/src/step/part21.cpp:38)

```cpp
  std::size_t operator()(std::string_view s) const noexcept {
    return std::hash<std::string_view>{}(s);
  }
```
<!-- context:end -->

## Connections
- [[NameHash]] - `method` [EXTRACTED]
- [[size_t_44]] - `references` [EXTRACTED]
- [[string_view_13]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_44
---
source_file: "src/step/part21.cpp"
type: "code"
community: "Exchange-File Parser"
location: "L44"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Exchange-File_Parser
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
- [[string_view]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Exchange-File_Parser
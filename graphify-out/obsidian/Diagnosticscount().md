---
source_file: "src/core/diagnostic.cpp"
type: "code"
community: "Real Files Tests"
location: "L62"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Real_Files_Tests
---

# Diagnostics::count()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::Diagnostics::count` · in [[diagnostic.cpp]] · [src/core/diagnostic.cpp:62](vscode://file/C:/Users/3agamawy/fieldgeom/src/core/diagnostic.cpp:62)

```cpp
std::uint64_t Diagnostics::count(std::string_view code) const {
  const auto it = counts_.find(code);
  return it == counts_.end() ? 0 : it->second.total;
}
```
<!-- context:end -->

## Connections
- [[Diagnostics]] - `method` [EXTRACTED]
- [[diagnostic.cpp]] - `contains` [EXTRACTED]
- [[string_view_4]] - `references` [EXTRACTED]
- [[uint64_t_3]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Real_Files_Tests
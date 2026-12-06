---
source_file: "src/core/diagnostic.cpp"
type: "code"
community: "Expected Face Loops"
location: "L55"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Expected_Face_Loops
---

# Diagnostics::by_code()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::Diagnostics::by_code` · in [[diagnostic.cpp]] · [src/core/diagnostic.cpp:55](vscode://file/C:/Users/3agamawy/fieldgeom/src/core/diagnostic.cpp:55)

```cpp
std::vector<Diagnostics::CodeCount> Diagnostics::by_code() const {
  std::vector<CodeCount> out;
  out.reserve(counts_.size());
  for (const auto& [code, c] : counts_) out.push_back({code, c.total, c.kept});
  return out;
}
```
<!-- context:end -->

## Connections
- [[CodeCount]] - `references` [EXTRACTED]
- [[Diagnostics]] - `method` [EXTRACTED]
- [[diagnostic.cpp]] - `contains` [EXTRACTED]
- [[vector_59]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Expected_Face_Loops
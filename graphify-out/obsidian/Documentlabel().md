---
source_file: "src/api/document.cpp"
type: "code"
community: "Community 267"
location: "L83"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_267
---

# Document::label()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::api::Document::label` · in [[document.cpp]] · [src/api/document.cpp:83](vscode://file/C:/Users/3agamawy/fieldgeom/src/api/document.cpp:83)

```cpp
std::string Document::label(std::size_t revision) const {
  const std::lock_guard<std::mutex> lock(mutex_);
  return revision < history_.size() ? std::string(history_.label(revision)) : std::string();
}
```
<!-- context:end -->

## Connections
- [[dot-label()_3]] - `calls` [INFERRED]
- [[dot-size()_3]] - `calls` [INFERRED]
- [[Document]] - `method` [EXTRACTED]
- [[document.cpp]] - `contains` [EXTRACTED]
- [[size_t_39]] - `references` [EXTRACTED]
- [[string_102]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_267
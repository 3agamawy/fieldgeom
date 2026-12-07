---
source_file: "src/api/engine.cpp"
type: "code"
community: "Community 159"
location: "L201"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_159
---

# EvalJob::samples()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::api::EvalJob::samples` · in [[engine.cpp]] · [src/api/engine.cpp:201](vscode://file/C:/Users/3agamawy/fieldgeom/src/api/engine.cpp:201)

```cpp
std::span<const eval::Sample> EvalJob::samples() const {
  return static_cast<const Impl&>(*core_).samples;
}
```
<!-- context:end -->

## Connections
- [[EvalJob]] - `method` [EXTRACTED]
- [[Sample_7]] - `references` [EXTRACTED]
- [[engine.cpp]] - `contains` [EXTRACTED]
- [[span_8]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_159
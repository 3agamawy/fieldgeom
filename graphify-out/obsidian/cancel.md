---
source_file: "src/api/engine.cpp"
type: "code"
community: "Community 83"
location: "L203"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_83
---

# cancel

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[engine.cpp]] · [src/api/engine.cpp:203](vscode://file/C:/Users/3agamawy/fieldgeom/src/api/engine.cpp:203)

```cpp
  std::atomic<bool> cancel{false};
```
<!-- context:end -->

## Connections
- [[JobCore]] - `defines` [EXTRACTED]
- [[JobJob()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_83
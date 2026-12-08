---
source_file: "src/api/engine.cpp"
type: "code"
community: "Community 109"
location: "L208"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_109
---

# cancel

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[engine.cpp]] · [src/api/engine.cpp:208](vscode://file/C:/Users/3agamawy/fieldgeom/src/api/engine.cpp:208)

```cpp
  std::atomic<bool> cancel{false};
```
<!-- context:end -->

## Connections
- [[JobCore]] - `defines` [EXTRACTED]
- [[JobJob()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_109
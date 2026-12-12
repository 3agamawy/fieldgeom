---
source_file: "python/native.cpp"
type: "code"
community: "Community 85"
location: "L92"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_85
---

# fg_engine_free()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[native.cpp]] · [python/native.cpp:92](vscode://file/C:/Users/3agamawy/fieldgeom/python/native.cpp:92)

```cpp
FG_OUT void fg_engine_free(void* engine) { delete static_cast<api::Engine*>(engine); }
```
<!-- context:end -->

## Connections
- [[FG_OUT]] - `references` [EXTRACTED]
- [[native.cpp]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_85
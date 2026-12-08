---
source_file: "python/native.cpp"
type: "code"
community: "Community 85"
location: "L112"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_85
---

# fg_scene_free()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[native.cpp]] · [python/native.cpp:112](vscode://file/C:/Users/3agamawy/fieldgeom/python/native.cpp:112)

```cpp
FG_OUT void fg_scene_free(void* scene) { delete static_cast<Scene*>(scene); }
```
<!-- context:end -->

## Connections
- [[FG_OUT]] - `references` [EXTRACTED]
- [[native.cpp]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_85
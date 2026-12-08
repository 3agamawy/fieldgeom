---
source_file: "src/brep/face_set_build.cpp"
type: "code"
community: "Community 151"
location: "L1155"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_151
---

# .flush()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[face_set_build.cpp]] · [src/brep/face_set_build.cpp:1155](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/face_set_build.cpp:1155)

```cpp
  void flush() {
    hash_.update(bytes_);
    bytes_.clear();
  }
```
<!-- context:end -->

## Connections
- [[dot-finish()_3]] - `calls` [EXTRACTED]
- [[dot-u8()]] - `calls` [EXTRACTED]
- [[Dump]] - `method` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_151
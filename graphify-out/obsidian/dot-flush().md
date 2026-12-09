---
source_file: "src/brep/face_set_build.cpp"
type: "code"
community: "Community 299"
location: "L1313"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_299
---

# .flush()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[face_set_build.cpp]] · [src/brep/face_set_build.cpp:1313](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/face_set_build.cpp:1313)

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
- [[clear_1]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_299
---
source_file: "src/brep/face_set_build.cpp"
type: "code"
community: "Community 196"
location: "L1149"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_196
---

# .u8()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[face_set_build.cpp]] · [src/brep/face_set_build.cpp:1149](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/face_set_build.cpp:1149)

```cpp
  void u8(std::uint8_t v) {
    bytes_.push_back(v);
    if (bytes_.size() >= 65536) {
      flush();
    }
  }
```
<!-- context:end -->

## Connections
- [[dot-Dump()]] - `calls` [EXTRACTED]
- [[dot-curve()_1]] - `calls` [EXTRACTED]
- [[dot-f64()]] - `calls` [EXTRACTED]
- [[dot-flag()_2]] - `calls` [EXTRACTED]
- [[dot-flush()]] - `calls` [EXTRACTED]
- [[dot-surface()_3]] - `calls` [EXTRACTED]
- [[dot-u32()]] - `calls` [EXTRACTED]
- [[Dump]] - `method` [EXTRACTED]
- [[uint8_t_2]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_196
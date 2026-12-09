---
source_file: "src/brep/face_set_build.cpp"
type: "code"
community: "Community 176"
location: "L1155"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_176
---

# .u32()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[face_set_build.cpp]] · [src/brep/face_set_build.cpp:1155](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/face_set_build.cpp:1155)

```cpp
  void u32(std::uint32_t v) {
    for (int i = 0; i < 4; ++i) {
      u8(static_cast<std::uint8_t>(v >> (8 * i)));
    }
  }
```
<!-- context:end -->

## Connections
- [[dot-curve()_1]] - `calls` [EXTRACTED]
- [[dot-first()]] - `calls` [EXTRACTED]
- [[dot-solid()_1]] - `calls` [EXTRACTED]
- [[dot-surface()_3]] - `calls` [EXTRACTED]
- [[dot-u8()]] - `calls` [EXTRACTED]
- [[Dump]] - `method` [EXTRACTED]
- [[uint32_t_18]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_176
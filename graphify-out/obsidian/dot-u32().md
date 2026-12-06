---
source_file: "src/brep/face_set_build.cpp"
type: "code"
community: "Report Totals"
location: "L665"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Report_Totals
---

# .u32()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[face_set_build.cpp]] · [src/brep/face_set_build.cpp:665](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/face_set_build.cpp:665)

```cpp
  void u32(std::uint32_t v) {
    for (int i = 0; i < 4; ++i) {
      u8(static_cast<std::uint8_t>(v >> (8 * i)));
    }
  }
```
<!-- context:end -->

## Connections
- [[dot-edge()_2]] - `calls` [EXTRACTED]
- [[dot-first()]] - `calls` [EXTRACTED]
- [[dot-solid()_1]] - `calls` [EXTRACTED]
- [[dot-u8()]] - `calls` [EXTRACTED]
- [[Dump]] - `method` [EXTRACTED]
- [[uint32_t_26]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Report_Totals
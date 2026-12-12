---
source_file: "src/brep/face_set_build.cpp"
type: "code"
community: "Community 113"
location: "L1162"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_113
---

# .f64()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[face_set_build.cpp]] · [src/brep/face_set_build.cpp:1162](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/face_set_build.cpp:1162)

```cpp
  void f64(double v) {
    const auto bits = std::bit_cast<std::uint64_t>(v);
    for (int i = 0; i < 8; ++i) {
      u8(static_cast<std::uint8_t>(bits >> (8 * i)));
    }
  }
```
<!-- context:end -->

## Connections
- [[dot-curve()_1]] - `calls` [EXTRACTED]
- [[dot-edge()_1]] - `calls` [EXTRACTED]
- [[dot-surface()_3]] - `calls` [EXTRACTED]
- [[dot-u8()]] - `calls` [EXTRACTED]
- [[dot-vec()]] - `calls` [EXTRACTED]
- [[Dump]] - `method` [EXTRACTED]
- [[FaceSetbuild_with()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_113
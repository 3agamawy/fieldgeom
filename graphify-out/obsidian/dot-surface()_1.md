---
source_file: "src/brep/face_set_build.cpp"
type: "code"
community: "Expected Geometry Data"
location: "L736"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Expected_Geometry_Data
---

# .surface()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[face_set_build.cpp]] · [src/brep/face_set_build.cpp:736](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/face_set_build.cpp:736)

```cpp
  void surface(std::uint32_t index) {
    if (!known(index < m_.surfaces.size())) {
      return;
    }
    const Surface& s = m_.surfaces[index];
    u8(static_cast<std::uint8_t>(s.kind));
    frame(s.frame);
    for (const double p : s.params) {
      f64(p);
    }
    flag(s.boxed);
    if (s.boxed) {
      vec(s.box.lo);
      vec(s.box.hi);
    }
  }
```
<!-- context:end -->

## Connections
- [[dot-f64()]] - `calls` [EXTRACTED]
- [[dot-flag()_2]] - `calls` [EXTRACTED]
- [[dot-frame()_1]] - `calls` [EXTRACTED]
- [[dot-known()_1]] - `calls` [EXTRACTED]
- [[dot-solid()_1]] - `calls` [EXTRACTED]
- [[dot-u8()]] - `calls` [EXTRACTED]
- [[dot-vec()]] - `calls` [EXTRACTED]
- [[Dump]] - `method` [EXTRACTED]
- [[uint32_t_2]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Expected_Geometry_Data
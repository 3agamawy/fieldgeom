---
source_file: "src/brep/face_set_build.cpp"
type: "code"
community: "Community 240"
location: "L1139"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_240
---

# .Dump()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[face_set_build.cpp]] · [src/brep/face_set_build.cpp:1139](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/face_set_build.cpp:1139)

```cpp
  explicit Dump(const Model& m) : m_(m) {
    for (const char c : std::string_view("fieldgeom.face_set.1")) {
      u8(static_cast<std::uint8_t>(c));
    }
  }
```
<!-- context:end -->

## Connections
- [[dot-u8()]] - `calls` [EXTRACTED]
- [[Dump]] - `method` [EXTRACTED]
- [[Model_18]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_240
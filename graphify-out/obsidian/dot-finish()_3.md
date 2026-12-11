---
source_file: "src/brep/face_set_build.cpp"
type: "code"
community: "Community 151"
location: "L1145"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_151
---

# .finish()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[face_set_build.cpp]] · [src/brep/face_set_build.cpp:1145](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/face_set_build.cpp:1145)

```cpp
  Digest finish() {
    flush();
    return hash_.finish();
  }
```
<!-- context:end -->

## Connections
- [[dot-flush()]] - `calls` [EXTRACTED]
- [[Digest]] - `references` [EXTRACTED]
- [[Dump]] - `method` [EXTRACTED]
- [[FaceSetbuild_with()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_151
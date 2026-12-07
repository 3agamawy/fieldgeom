---
source_file: "src/brep/bricks_build.cpp"
type: "code"
community: "Community 104"
location: "L67"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_104
---

# Shared

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[bricks_build.cpp]] · [src/brep/bricks_build.cpp:67](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/bricks_build.cpp:67)

```cpp
struct Shared {
  const FaceSet& set;
  const FaceSet::Data& d;
  BrickOptions options;
  std::vector<std::vector<Corner>> corners;  // by face
  std::vector<std::vector<Link>> chains;     // by edge
};
```
<!-- context:end -->

## Connections
- [[dot-Encoder()]] - `references` [EXTRACTED]
- [[dot-Task()]] - `references` [EXTRACTED]
- [[BrickOptions]] - `references` [EXTRACTED]
- [[Corner]] - `references` [EXTRACTED]
- [[Data_1]] - `references` [EXTRACTED]
- [[Encoder]] - `references` [EXTRACTED]
- [[FaceSet_3]] - `references` [EXTRACTED]
- [[Link]] - `references` [EXTRACTED]
- [[Task]] - `references` [EXTRACTED]
- [[bricks_build.cpp]] - `contains` [EXTRACTED]
- [[chains]] - `defines` [EXTRACTED]
- [[corners_1]] - `defines` [EXTRACTED]
- [[options_1]] - `defines` [EXTRACTED]
- [[vector_4]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_104
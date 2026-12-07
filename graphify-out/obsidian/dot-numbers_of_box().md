---
source_file: "src/brep/bricks_build.cpp"
type: "code"
community: "Community 89"
location: "L503"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_89
---

# .numbers_of_box()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[bricks_build.cpp]] · [src/brep/bricks_build.cpp:503](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/bricks_build.cpp:503)

```cpp
  void numbers_of_box(const Box3& b, const Vec3& from) {
    put(b.lo - from);
    put(b.hi - from);
  }
```
<!-- context:end -->

## Connections
- [[dot-boundary()]] - `calls` [EXTRACTED]
- [[dot-box()_1]] - `calls` [EXTRACTED]
- [[dot-put()]] - `calls` [EXTRACTED]
- [[Box3]] - `references` [EXTRACTED]
- [[Encoder]] - `method` [EXTRACTED]
- [[Vec3]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_89
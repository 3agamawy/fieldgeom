---
source_file: "src/brep/bricks_build.cpp"
type: "code"
community: "Community 224"
location: "L624"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_224
---

# .grow()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[bricks_build.cpp]] · [src/brep/bricks_build.cpp:624](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/bricks_build.cpp:624)

```cpp
    T* grow(std::size_t n) {
      if (n > v_.size()) {
        v_.resize(n);
      }
      return v_.data();
    }
```
<!-- context:end -->

## Connections
- [[dot-resize()]] - `calls` [EXTRACTED]
- [[Array_1]] - `method` [EXTRACTED]
- [[size_t_24]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_224
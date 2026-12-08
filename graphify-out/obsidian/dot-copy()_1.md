---
source_file: "src/brep/bricks_build.cpp"
type: "code"
community: "Community 180"
location: "L679"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_180
---

# .copy()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[bricks_build.cpp]] · [src/brep/bricks_build.cpp:679](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/bricks_build.cpp:679)

```cpp
  template <class T>
  std::vector<T> copy(const T* at, std::size_t n) const {
    return std::vector<T>(at, at + n);
  }
```
<!-- context:end -->

## Connections
- [[OnThreads]] - `method` [EXTRACTED]
- [[size_t_16]] - `references` [EXTRACTED]
- [[vector_39]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_180
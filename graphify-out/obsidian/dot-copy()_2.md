---
source_file: "src/brep/bricks_build.cpp"
type: "code"
community: "Community 217"
location: "L709"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_217
---

# .copy()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[bricks_build.cpp]] · [src/brep/bricks_build.cpp:709](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/bricks_build.cpp:709)

```cpp
  template <class T>
  std::vector<T> copy(const T* at, std::size_t n) const {
    return std::vector<T>(at, at + n);
  }
```
<!-- context:end -->

## Connections
- [[OnThreads]] - `method` [EXTRACTED]
- [[size_t_18]] - `references` [EXTRACTED]
- [[vector_48]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_217
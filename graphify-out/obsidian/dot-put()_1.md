---
source_file: "src/brep/bricks_build.cpp"
type: "code"
community: "Community 224"
location: "L692"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_224
---

# .put()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[bricks_build.cpp]] · [src/brep/bricks_build.cpp:692](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/bricks_build.cpp:692)

```cpp
  template <class T>
  const T* put(Array<T>& to, const std::vector<T>& from) const {
    to.all() = from;
    return to.data();
  }
```
<!-- context:end -->

## Connections
- [[Array_1]] - `references` [EXTRACTED]
- [[OnThreads]] - `method` [EXTRACTED]
- [[vector_53]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_224
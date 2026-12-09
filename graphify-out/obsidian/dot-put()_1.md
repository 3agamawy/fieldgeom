---
source_file: "src/brep/bricks_build.cpp"
type: "code"
community: "Community 157"
location: "L718"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_157
---

# .put()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[bricks_build.cpp]] · [src/brep/bricks_build.cpp:718](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/bricks_build.cpp:718)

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
- [[vector_32]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_157
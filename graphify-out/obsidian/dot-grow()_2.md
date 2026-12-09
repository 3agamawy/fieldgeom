---
source_file: "src/brep/bricks_build.cpp"
type: "code"
community: "Community 157"
location: "L647"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_157
---

# .grow()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[bricks_build.cpp]] · [src/brep/bricks_build.cpp:647](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/bricks_build.cpp:647)

```cpp
    // The old and the new are held at once while it moves, so it grows by an eighth more than it
    // needs, not by what the library would take (plans/P6.md, item 3).
    T* grow(std::size_t n) {
      if (n > v_.size()) {
        if (n > v_.capacity()) {
          v_.reserve(std::max(n, v_.capacity() + v_.capacity() / 8));
        }
        v_.resize(n);
      }
      return v_.data();
    }
```
<!-- context:end -->

## Connections
- [[dot-resize()]] - `calls` [EXTRACTED]
- [[Array_1]] - `method` [EXTRACTED]
- [[size_t_11]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_157
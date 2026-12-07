---
source_file: "src/brep/bricks_build.cpp"
type: "code"
community: "Community 154"
location: "L116"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_154
---

# .start()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[bricks_build.cpp]] · [src/brep/bricks_build.cpp:116](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/bricks_build.cpp:116)

```cpp
  // The box about c with the half sides a, b and d.
  void start(const Vec3& c, const Vec3& a, const Vec3& b, const Vec3& d) {
    for (int k = 0; k < 8; ++k) {
      at[k] = c + ((k & 1) != 0 ? a : -a) + ((k & 2) != 0 ? b : -b) + ((k & 4) != 0 ? d : -d);
    }
  }
```
<!-- context:end -->

## Connections
- [[dot-start()]] - `calls` [EXTRACTED]
- [[Corners]] - `method` [EXTRACTED]
- [[Vec3]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_154
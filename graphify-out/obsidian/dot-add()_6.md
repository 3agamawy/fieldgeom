---
source_file: "src/brep/bricks_build.cpp"
type: "code"
community: "Community 157"
location: "L320"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_157
---

# .add()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[bricks_build.cpp]] · [src/brep/bricks_build.cpp:320](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/bricks_build.cpp:320)

```cpp
  std::uint32_t add(brick::CurveT<double> k, const Box3& b) {
    k.lo = flat(b.lo - mid_);
    k.hi = flat(b.hi - mid_);
    t_.curves.push_back(k);
    return static_cast<std::uint32_t>(t_.curves.size() - 1);
  }
```
<!-- context:end -->

## Connections
- [[dot-box()]] - `calls` [EXTRACTED]
- [[dot-edge()_3]] - `calls` [EXTRACTED]
- [[dot-link()_1]] - `calls` [EXTRACTED]
- [[Box3]] - `references` [EXTRACTED]
- [[CurveT]] - `references` [EXTRACTED]
- [[Filler]] - `method` [EXTRACTED]
- [[Point_1]] - `calls` [EXTRACTED]
- [[flat()]] - `calls` [EXTRACTED]
- [[uint32_t_19]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_157
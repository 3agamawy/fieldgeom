---
source_file: "src/brep/bricks_build.cpp"
type: "code"
community: "Community 157"
location: "L329"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_157
---

# .box()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[bricks_build.cpp]] · [src/brep/bricks_build.cpp:329](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/bricks_build.cpp:329)

```cpp
  std::uint32_t box(std::uint32_t kind, const Box3& b) {
    brick::CurveT<double> k{};
    k.kind = kind;
    return add(k, b);
  }
```
<!-- context:end -->

## Connections
- [[dot-add()_11]] - `calls` [EXTRACTED]
- [[dot-all()_1]] - `calls` [EXTRACTED]
- [[dot-freeform()]] - `calls` [EXTRACTED]
- [[dot-link()_1]] - `calls` [EXTRACTED]
- [[dot-tip()]] - `calls` [EXTRACTED]
- [[Box3]] - `references` [EXTRACTED]
- [[Filler]] - `method` [EXTRACTED]
- [[uint32_t_21]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_157
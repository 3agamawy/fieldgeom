---
source_file: "src/compile/formula_edges.cpp"
type: "code"
community: "Community 240"
location: "L400"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_240
---

# .point()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[formula_edges.cpp]] · [src/compile/formula_edges.cpp:400](vscode://file/C:/Users/3agamawy/fieldgeom/src/compile/formula_edges.cpp:400)

```cpp
  void point(Vec3 c, Vec3 into, std::uint32_t step) {
    if (clear_of(c, step, step, all_) > kStop) return;
    Surface s{Surface::kCone, c, into, 0.0, 0.0, step, 0};
    f::Edge e = blank(c, f::kLine, s, s);
    set(e.axis, into);
    set(e.into, into);
    formula_.edges.push_back(e);
  }
```
<!-- context:end -->

## Connections
- [[dot-active()]] - `calls` [EXTRACTED]
- [[dot-add()_10]] - `calls` [EXTRACTED]
- [[dot-blank()]] - `calls` [EXTRACTED]
- [[dot-clear_of()]] - `calls` [EXTRACTED]
- [[dot-corner()_1]] - `calls` [EXTRACTED]
- [[dot-find_pairs()]] - `calls` [EXTRACTED]
- [[Finder]] - `method` [EXTRACTED]
- [[Vec3]] - `references` [EXTRACTED]
- [[uint32_t_45]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_240
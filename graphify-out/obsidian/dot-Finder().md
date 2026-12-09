---
source_file: "src/compile/formula_edges.cpp"
type: "code"
community: "Community 114"
location: "L40"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_114
---

# .Finder()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[formula_edges.cpp]] · [src/compile/formula_edges.cpp:40](vscode://file/C:/Users/3agamawy/fieldgeom/src/compile/formula_edges.cpp:40)

```cpp
  Finder(const Program& program, Formula& formula)
      : formula_(formula), view_(formula.view()), box_(program.bounds) {
    view_.edges = nullptr;
    view_.edge_count = 0;
    all_ = f::all_steps(view_);
  }
```
<!-- context:end -->

## Connections
- [[Finder]] - `method` [EXTRACTED]
- [[Formula_3]] - `references` [EXTRACTED]
- [[Program]] - `references` [EXTRACTED]
- [[make_edges()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_114
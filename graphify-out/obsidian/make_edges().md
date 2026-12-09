---
source_file: "src/compile/formula_edges.cpp"
type: "code"
community: "Community 114"
location: "L711"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_114
---

# make_edges()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[formula_edges.cpp]] · [src/compile/formula_edges.cpp:711](vscode://file/C:/Users/3agamawy/fieldgeom/src/compile/formula_edges.cpp:711)

```cpp
bool make_edges(const Program& program, Formula& formula) {
  formula.edges.clear();
  formula.with_edges = false;
  formula.with_edges = Finder(program, formula).run();
  if (!formula.with_edges) formula.edges.clear();
  formula.spaces =
      std::ranges::any_of(formula.edges, [](const f::Edge& e) { return e.kind == f::kSpace; });
  return formula.with_edges;
}
```
<!-- context:end -->

## Connections
- [[dot-Finder()]] - `calls` [EXTRACTED]
- [[Formula_3]] - `references` [EXTRACTED]
- [[Program]] - `references` [EXTRACTED]
- [[formula_edges.cpp]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_114
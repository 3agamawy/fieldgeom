---
source_file: "tests/boundary_test.cpp"
type: "code"
community: "Community 195"
location: "L61"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_195
---

# .Quick()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[boundary_test.cpp]] · [tests/boundary_test.cpp:61](vscode://file/C:/Users/3agamawy/fieldgeom/tests/boundary_test.cpp:61)

```cpp
  explicit Quick(const fg::compile::Program& program) {
    std::string why;
    EXPECT_TRUE(fg::compile::make_formula(program, formula, why)) << why;
    with_edges = formula;
    fg::compile::make_edges(program, with_edges);
    if (formula.cell[0] > 0.0F) {
      map.resize(fg::prim::formula::kMapCells);
      for (std::uint32_t i = 0; i < map.size(); ++i) map[i] = map_cell(formula.view(), i);
    }
  }
```
<!-- context:end -->

## Connections
- [[dot-view()_2]] - `calls` [INFERRED]
- [[Program]] - `references` [EXTRACTED]
- [[Quick]] - `method` [EXTRACTED]
- [[map_cell()]] - `calls` [INFERRED]

#graphify/code #graphify/EXTRACTED #community/Community_195
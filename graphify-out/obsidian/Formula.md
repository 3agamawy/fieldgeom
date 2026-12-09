---
source_file: "include/fieldgeom/compile/formula.h"
type: "code"
community: "Community 25"
location: "L16"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_25
---

# Formula

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::compile::Formula` · in [[compileformula.h]] · [include/fieldgeom/compile/formula.h:16](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/compile/formula.h:16)

```cpp
struct Formula {
  // Where a face comes from: a leaf of the program and the number of the face there.
  struct From {
    std::uint32_t leaf = 0;
    std::uint32_t face = 0;
  };
  // A simple shape in its place, in float64: q = turn * (p - at), and sizes in world millimetres.
  struct Shape {
    double at[3] = {0.0, 0.0, 0.0};
    double turn[3][3] = {{1.0, 0.0, 0.0}, {0.0, 1.0, 0.0}, {0.0, 0.0, 1.0}};
    double k[4] = {0.0, 0.0, 0.0, 0.0};
    double round = 0.0;  // of a plate
    std::uint32_t kind = 0;
  };
  std::vector<prim::formula::Step> steps;
  std::vector<Shape> shapes;               // per step
  std::vector<prim::formula::Edge> edges;  // once make_edges() was asked for them
  bool with_edges = false;
  bool spaces = false;                    // some are kSpace
  std::vector<std::uint32_t> from;        // per step: its leaf, or kPlateFrom + where in `plates`
  std::vector<std::vector<From>> plates;  // per plate: for each of its 18 faces
  double centre[3] = {0.0, 0.0, 0.0};
  bool grown = false;                  // something in it is grown or shrunk
  float cell[3] = {0.0F, 0.0F, 0.0F};  // prim::formula::View

  static constexpr std::uint32_t kPlateFrom = 0x80000000U;
  prim::formula::View view() const {
    static constexpr prim::formula::Edge kNone{};
    return {steps.data(),
            static_cast<std::uint32_t>(steps.size()),
            with_edges ? static_cast<std::uint32_t>(edges.size()) : 0U,
            !with_edges ? nullptr : (edges.empty() ? &kNone : edges.data()),
            {centre[0], centre[1], centre[2]},
            spaces ? 1U : 0U,
            grown ? 1U : 0U,
            {cell[0], cell[1], cell[2]},
            nullptr};
  }
  // What an Answer's step and face are in the program.
  From source(std::uint32_t step, std::uint32_t face) const {
    const std::uint32_t f = from[step];
    return f < kPlateFrom ? From{f, face} : plates[f - kPlateFrom][face];
  }
};
```
<!-- context:end -->

## Connections
- [[dot-source()]] - `method` [EXTRACTED]
- [[dot-view()_1]] - `method` [EXTRACTED]
- [[Edge_12]] - `references` [EXTRACTED]
- [[From]] - `defines` [EXTRACTED]
- [[Shape_1]] - `contains` [EXTRACTED]
- [[Step]] - `references` [EXTRACTED]
- [[cell_4]] - `defines` [EXTRACTED]
- [[centre_4]] - `defines` [EXTRACTED]
- [[compileformula.h]] - `contains` [EXTRACTED]
- [[edges_6]] - `defines` [EXTRACTED]
- [[grown_1]] - `defines` [EXTRACTED]
- [[kPlateFrom]] - `defines` [EXTRACTED]
- [[plates_1]] - `defines` [EXTRACTED]
- [[shapes]] - `defines` [EXTRACTED]
- [[spaces_1]] - `defines` [EXTRACTED]
- [[steps_3]] - `defines` [EXTRACTED]
- [[uint32_t_52]] - `references` [EXTRACTED]
- [[vector_60]] - `references` [EXTRACTED]
- [[with_edges_1]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_25
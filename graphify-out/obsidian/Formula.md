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
  std::vector<prim::formula::Step> steps;
  std::vector<std::uint32_t> from;        // per step: its leaf, or kPlateFrom + where in `plates`
  std::vector<std::vector<From>> plates;  // per plate: for each of its 18 faces
  double centre[3] = {0.0, 0.0, 0.0};

  static constexpr std::uint32_t kPlateFrom = 0x80000000U;
  prim::formula::View view() const {
    return {
        steps.data(), static_cast<std::uint32_t>(steps.size()), {centre[0], centre[1], centre[2]}};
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
- [[From]] - `defines` [EXTRACTED]
- [[Step]] - `references` [EXTRACTED]
- [[centre_2]] - `defines` [EXTRACTED]
- [[compileformula.h]] - `contains` [EXTRACTED]
- [[kPlateFrom]] - `defines` [EXTRACTED]
- [[plates_1]] - `defines` [EXTRACTED]
- [[steps_1]] - `defines` [EXTRACTED]
- [[uint32_t_38]] - `references` [EXTRACTED]
- [[vector_46]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_25
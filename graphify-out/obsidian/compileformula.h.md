---
source_file: "include/fieldgeom/compile/formula.h"
type: "code"
community: "Community 26"
location: "L1"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_26
---

# compile/formula.h

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

File [include/fieldgeom/compile/formula.h](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/compile/formula.h) · 42 lines

Recent commits:

- 2026-12-07 · `6a9ea8b64` · The formula of a design runs on the GPU, many designs at once

Opening comment:

```cpp
// Sign convention: NEGATIVE inside (union = min). Units: millimetres.
//
// A program as the short list of steps that the GPU runs (prim/formula.h). It takes microseconds:
// nothing is worked out but the places of the simple shapes, and which of them make a plate with
// rounded corners together.
```

> [!abstract]- Full source (42 lines)
> ```cpp
> // Sign convention: NEGATIVE inside (union = min). Units: millimetres.
> //
> // A program as the short list of steps that the GPU runs (prim/formula.h). It takes microseconds:
> // nothing is worked out but the places of the simple shapes, and which of them make a plate with
> // rounded corners together.
> #pragma once
>
> #include <string>
> #include <vector>
>
> #include "fieldgeom/compile/program.h"
> #include "fieldgeom/prim/formula.h"
>
> namespace fg::compile {
>
> struct Formula {
>   // Where a face comes from: a leaf of the program and the number of the face there.
>   struct From {
>     std::uint32_t leaf = 0;
>     std::uint32_t face = 0;
>   };
>   std::vector<prim::formula::Step> steps;
>   std::vector<std::uint32_t> from;        // per step: its leaf, or kPlateFrom + where in `plates`
>   std::vector<std::vector<From>> plates;  // per plate: for each of its 18 faces
>   double centre[3] = {0.0, 0.0, 0.0};
>
>   static constexpr std::uint32_t kPlateFrom = 0x80000000U;
>   prim::formula::View view() const {
>     return {
>         steps.data(), static_cast<std::uint32_t>(steps.size()), {centre[0], centre[1], centre[2]}};
>   }
>   // What an Answer's step and face are in the program.
>   From source(std::uint32_t step, std::uint32_t face) const {
>     const std::uint32_t f = from[step];
>     return f < kPlateFrom ? From{f, face} : plates[f - kPlateFrom][face];
>   }
> };
>
> // False, with `why`: it holds an imported solid, or is nested too deeply.
> bool make_formula(const Program& program, Formula& out, std::string& why);
>
> }  // namespace fg::compile
> ```
<!-- context:end -->

## Connections
- [[Formula]] - `contains` [EXTRACTED]
- [[boundary_test.cpp]] - `imports` [EXTRACTED]
- [[design_speed.cpp]] - `imports` [EXTRACTED]
- [[engine.cpp]] - `imports` [EXTRACTED]
- [[formula.cpp]] - `imports` [EXTRACTED]
- [[formula_evaluator.h]] - `imports` [EXTRACTED]
- [[primformula.h]] - `imports` [EXTRACTED]
- [[program.h]] - `imports` [EXTRACTED]
- [[string_96]] - `imports` [EXTRACTED]
- [[vector_98]] - `imports` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_26
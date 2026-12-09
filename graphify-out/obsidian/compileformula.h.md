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

File [include/fieldgeom/compile/formula.h](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/compile/formula.h) · 68 lines

Recent commits:

- 2026-12-08 · `3dae35261` · Exact distances at edges from a design's formula, and a map of which shapes matter where
- 2026-12-07 · `6a9ea8b64` · The formula of a design runs on the GPU, many designs at once

Opening comment:

```cpp
// Sign convention: NEGATIVE inside (union = min). Units: millimetres.
//
// A program as the short list of steps that the GPU runs (prim/formula.h). It takes microseconds:
// nothing is worked out but the places of the simple shapes, and which of them make a plate with
// rounded corners together.
```

> [!abstract]- Full source (68 lines)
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
>   // A simple shape in its place, in float64: q = turn * (p - at), and sizes in world millimetres.
>   struct Shape {
>     double at[3] = {0.0, 0.0, 0.0};
>     double turn[3][3] = {{1.0, 0.0, 0.0}, {0.0, 1.0, 0.0}, {0.0, 0.0, 1.0}};
>     double k[4] = {0.0, 0.0, 0.0, 0.0};
>     double round = 0.0;  // of a plate
>     std::uint32_t kind = 0;
>   };
>   std::vector<prim::formula::Step> steps;
>   std::vector<Shape> shapes;               // per step
>   std::vector<prim::formula::Edge> edges;  // once make_edges() was asked for them
>   bool with_edges = false;
>   bool spaces = false;                    // some are kSpace
>   std::vector<std::uint32_t> from;        // per step: its leaf, or kPlateFrom + where in `plates`
>   std::vector<std::vector<From>> plates;  // per plate: for each of its 18 faces
>   double centre[3] = {0.0, 0.0, 0.0};
>   bool grown = false;                  // something in it is grown or shrunk
>   float cell[3] = {0.0F, 0.0F, 0.0F};  // prim::formula::View
>
>   static constexpr std::uint32_t kPlateFrom = 0x80000000U;
>   prim::formula::View view() const {
>     static constexpr prim::formula::Edge kNone{};
>     return {steps.data(),
>             static_cast<std::uint32_t>(steps.size()),
>             with_edges ? static_cast<std::uint32_t>(edges.size()) : 0U,
>             !with_edges ? nullptr : (edges.empty() ? &kNone : edges.data()),
>             {centre[0], centre[1], centre[2]},
>             spaces ? 1U : 0U,
>             grown ? 1U : 0U,
>             {cell[0], cell[1], cell[2]},
>             nullptr};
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
> // Works out the edges of the part, for distances that the formula alone does not give. False: the
> // part has no end, or something in it is grown or shrunk. Then the formula does without them.
> bool make_edges(const Program& program, Formula& formula);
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
- [[formula_edges.cpp]] - `imports` [EXTRACTED]
- [[formula_evaluator.h]] - `imports` [EXTRACTED]
- [[formula_gaps.cpp]] - `imports` [EXTRACTED]
- [[primformula.h]] - `imports` [EXTRACTED]
- [[program.h]] - `imports` [EXTRACTED]
- [[simulator.cpp]] - `imports` [EXTRACTED]
- [[string_111]] - `imports` [EXTRACTED]
- [[vector_117]] - `imports` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_26
---
source_file: "include/fieldgeom/boundary/table.h"
type: "code"
community: "Community 225"
location: "L1"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_225
---

# table.h

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

File [include/fieldgeom/boundary/table.h](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/boundary/table.h) · 55 lines

Recent commits:

- 2026-12-08 · `0b23567a3` · Simulations as a job of the engine and from Python, and a quicker table
- 2026-12-07 · `eea70728e` · Boundary: the faces, edges and corners of a designed part

Opening comment:

```cpp
// Sign convention: NEGATIVE inside (union = min). Units: millimetres.
//
// The faces, edges and corners of a part that is designed here (docs/DECISIONS.md, U33).
//
// A design is a min and max of simple pieces. That gives the side of every point and a lower bound
// of its distance, but near an edge where two pieces cut each other the nearest point lies on that
// edge, which no piece knows about. The table has those edges. It turns the design into one solid
// that the exact reference, the bricks and the GPU take as they take a solid from a STEP file.
//
// The formula stays the design. The table is worked out from it, is only read, and is made again
// after every change. Every decision (is there an edge here, on which side is the material) is made
// by asking the formula. Nothing is healed: where the numbers cannot tell, there is no table, and
// `why` says what stands in the way.
```

> [!abstract]- Full source (55 lines)
> ```cpp
> // Sign convention: NEGATIVE inside (union = min). Units: millimetres.
> //
> // The faces, edges and corners of a part that is designed here (docs/DECISIONS.md, U33).
> //
> // A design is a min and max of simple pieces. That gives the side of every point and a lower bound
> // of its distance, but near an edge where two pieces cut each other the nearest point lies on that
> // edge, which no piece knows about. The table has those edges. It turns the design into one solid
> // that the exact reference, the bricks and the GPU take as they take a solid from a STEP file.
> //
> // The formula stays the design. The table is worked out from it, is only read, and is made again
> // after every change. Every decision (is there an edge here, on which side is the material) is made
> // by asking the formula. Nothing is healed: where the numbers cannot tell, there is no table, and
> // `why` says what stands in the way.
> #pragma once
>
> #include <memory>
> #include <string>
>
> #include "fieldgeom/brep/face_set.h"
> #include "fieldgeom/brep/model.h"
> #include "fieldgeom/compile/program.h"
>
> namespace fg::boundary {
>
> struct Table {
>   std::shared_ptr<const compile::Program> program;  // the design as one solid. Null: no table
>   std::shared_ptr<const brep::Model> model;         // its faces, edges and corners
>   std::shared_ptr<const brep::FaceSet> solid;       // the same, prepared for distances
>   std::string why;                                  // why there is no table
>   double seconds = 0.0;                             // what it took
> };
>
> // What the last call worked out and the next one can use again: where two surfaces meet, and where
> // a curve passes through a third. For the versions of one design. Calls that share one take turns.
> class Memory {
>  public:
>   Memory();
>   ~Memory();
>   struct Impl;
>   Impl& impl() { return *impl_; }
>
>  private:
>   std::unique_ptr<Impl> impl_;
> };
>
> // Takes a design of planes, spheres, boxes, cylinders, capsules, cones and tori under any union,
> // intersection, difference and complement. An offset and an imported solid have no table yet, and
> // neither has a shape without an end. The finished table is held against the formula at points on
> // both sides of every face of every piece; one that disagrees is refused.
> //
> // `threads` share the work, and with a `memory` only what changed since the last call is worked
> // out again. The table does not depend on either.
> Table build(const compile::Program& design, unsigned threads = 1, Memory* memory = nullptr);
>
> }  // namespace fg::boundary
> ```
<!-- context:end -->

## Connections
- [[Memory_4]] - `imports` [EXTRACTED]
- [[Memory]] - `contains` [EXTRACTED]
- [[Model_20]] - `imports` [EXTRACTED]
- [[Model_35]] - `imports` [EXTRACTED]
- [[Table]] - `contains` [EXTRACTED]
- [[boundary_test.cpp]] - `imports` [EXTRACTED]
- [[brepmodel.h]] - `imports` [EXTRACTED]
- [[design_speed.cpp]] - `imports` [EXTRACTED]
- [[face_set.h]] - `imports` [EXTRACTED]
- [[formula_gaps.cpp]] - `imports` [EXTRACTED]
- [[program.h]] - `imports` [EXTRACTED]
- [[scene.cpp]] - `imports` [EXTRACTED]
- [[string_148]] - `imports` [EXTRACTED]
- [[table.cpp]] - `imports` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_225
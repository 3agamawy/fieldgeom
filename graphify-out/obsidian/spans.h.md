---
source_file: "src/view/spans.h"
type: "code"
community: "Community 344"
location: "L1"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_344
---

# spans.h

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

File [src/view/spans.h](vscode://file/C:/Users/3agamawy/fieldgeom/src/view/spans.h) · 50 lines

Recent commits:

- 2026-12-11 · `e7fd5d6b8` · Phase 1.5: three surface paths, scan read-outs, curvature, making checks, round features and their edits

Opening comment:

```cpp
// Sign convention: NEGATIVE inside (union = min). Units: millimetres.
//
// The spans of a ray: the stretches of it that lie in the material, taken from the equations of
// the pieces of a design and combined as the design combines the pieces (Roth 1982,
// docs/REFERENCES.md). Used by the direct view to find where a ray enters, which the field then
// has to confirm. Plain float64 without bounds: whatever is a close call is said to be one, and
// the caller follows such a ray step by step.
```

> [!abstract]- Full source (50 lines)
> ```cpp
> // Sign convention: NEGATIVE inside (union = min). Units: millimetres.
> //
> // The spans of a ray: the stretches of it that lie in the material, taken from the equations of
> // the pieces of a design and combined as the design combines the pieces (Roth 1982,
> // docs/REFERENCES.md). Used by the direct view to find where a ray enters, which the field then
> // has to confirm. Plain float64 without bounds: whatever is a close call is said to be one, and
> // the caller follows such a ray step by step.
> #pragma once
>
> #include <cstdint>
> #include <vector>
>
> #include "fieldgeom/compile/program.h"
> #include "fieldgeom/view/camera.h"
>
> namespace fg::view::spans {
>
> struct Piece {
>   compile::LeafKind kind = compile::LeafKind::Sphere;
>   prim::Params params{};
>   double m[3][3] = {{1.0, 0.0, 0.0}, {0.0, 1.0, 0.0}, {0.0, 0.0, 1.0}};  // world to its own frame
>   double c[3] = {0.0, 0.0, 0.0};
> };
>
> struct Tape {
>   std::vector<Piece> pieces;
>   std::vector<compile::Instr> tape;
> };
>
> // True when every piece is a plane, a sphere, a box, a cylinder, a capsule or a cone and nothing
> // but minimum, maximum and negation combines them.
> bool possible(const compile::Program& program);
>
> Tape prepare(const compile::Program& program);
>
> enum class Kind : std::uint8_t {
>   Entry,   // the ray enters the material at `t`
>   Miss,    // it meets no material behind `from`
>   Unsure,  // a close call, or the ray starts in the material: ask the field
> };
>
> struct Answer {
>   Kind kind = Kind::Unsure;
>   double t = 0.0;
> };
>
> // `guard`: a piece of material thinner than this along the ray counts as a close call.
> Answer follow(const Tape& tape, const Ray& ray, double from, double guard);
>
> }  // namespace fg::view::spans
> ```
<!-- context:end -->

## Connections
- [[Answer_3]] - `contains` [EXTRACTED]
- [[Kind_6]] - `contains` [EXTRACTED]
- [[Piece_3]] - `contains` [EXTRACTED]
- [[Tape]] - `contains` [EXTRACTED]
- [[camera.h]] - `imports` [EXTRACTED]
- [[cstdint]] - `imports` [EXTRACTED]
- [[direct.cpp]] - `imports` [EXTRACTED]
- [[program.h]] - `imports` [EXTRACTED]
- [[spans.cpp]] - `imports` [EXTRACTED]
- [[vector_155]] - `imports` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_344
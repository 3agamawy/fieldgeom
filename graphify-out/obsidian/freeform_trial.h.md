---
source_file: "bench/freeform_trial.h"
type: "code"
community: "Community 92"
location: "L1"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_92
---

# freeform_trial.h

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

File [bench/freeform_trial.h](vscode://file/C:/Users/3agamawy/fieldgeom/bench/freeform_trial.h) · 85 lines

Recent commits:

- 2026-12-08 · `2e9e35cc4` · bench: the freeform trial as it passed, and its result

Opening comment:

```cpp
// Sign convention: NEGATIVE inside (union = min). Units: millimetres.
//
// The trial of docs/specs/FREEFORM_GPU.md: the nearest point of a part's freeform faces, on the
// GPU. This file is what the two sides share.
//
// Beforehand the processor cuts every face into small pieces, all of one kind: a polynomial of
// degree 3 in each of its two parameters, in a frame of its own, which stays within `err` of the
// face. With each piece goes how much its shape changes over it. At the low point found, that
// tells whether there can be a lower one. The pieces are small, so float32 is enough.
```

> [!abstract]- Full source (85 lines)
> ```cpp
> // Sign convention: NEGATIVE inside (union = min). Units: millimetres.
> //
> // The trial of docs/specs/FREEFORM_GPU.md: the nearest point of a part's freeform faces, on the
> // GPU. This file is what the two sides share.
> //
> // Beforehand the processor cuts every face into small pieces, all of one kind: a polynomial of
> // degree 3 in each of its two parameters, in a frame of its own, which stays within `err` of the
> // face. With each piece goes how much its shape changes over it. At the low point found, that
> // tells whether there can be a lower one. The pieces are small, so float32 is enough.
> #pragma once
>
> #include <cstddef>
> #include <cstdint>
> #include <string>
> #include <vector>
>
> #include "fieldgeom/core/vec.h"
>
> namespace fg::trial {
>
> inline constexpr std::uint32_t kNone = 0xffffffffU;
>
> // The place at (s, t), both from -0.5 to 0.5, is centre + sum of c[i][j] s^i t^j.
> struct Piece {
>   float c[4][4][3];
>   double centre[3];
>   float uv[4];  // the parameters at s = t = 0 and how they change with s and with t
>   // How much the second derivatives of half the squared distance (ss, st and tt) can differ between
>   // two places of the piece, for a point on the piece itself. What a point farther off adds is
>   // worked out for each point. `loss`: what rounding does to that, times the distance.
>   float vary[3];
>   float loss[3];
>   float err;
>   std::uint32_t root;  // the nodes over the sides of its face. kNone: the boundary is not near
>   std::uint32_t ends;  // where the surface ends at a side of the piece, as bits 0 to 3
> };
>
> struct Node {
>   float lo[2][3], hi[2][3];  // the boxes of its two children, relative to the centre of the part
>   std::uint32_t child[2];    // with the top bit: a piece
> };
> inline constexpr std::uint32_t kIsPiece = 0x80000000U;
>
> // A straight bit of the boundary in the plane of the parameters, in millimetres.
> struct Side {
>   float a[2], b[2];
>   float band;
>   std::uint32_t before, after;
> };
> struct SideNode {
>   float lo[2], hi[2];
>   float band;
>   std::uint32_t child[2];
>   std::uint32_t first, count;
> };
>
> struct Part {
>   double centre[3];
>   std::vector<Piece> pieces;
>   std::vector<Node> nodes;
>   std::vector<Side> sides;
>   std::vector<SideNode> side_nodes;
> };
>
> struct Answer {
>   float lo, hi;         // the distance to the faces, their edges included
>   std::int8_t side;     // +1: on the side the surface's normal points to. 0: not certain
>   std::uint8_t open;    // handed back: no answer
>   std::uint16_t looks;  // pieces looked at
> };
> inline constexpr float kFar = 1e30F;
>
> // A point, and how far the nearest edge of a freeform face is. Both sides of the trial are given
> // that: the engine finds it elsewhere, and only places inside the faces are looked for here.
> struct Query {
>   Vec3 at;
>   double edge = 0.0;
> };
>
> // Answers all points and gives the seconds it took: on the GPU alone, and with both copies. False:
> // the GPU failed, and `why` says how.
> bool search(const Part& part, const std::vector<Query>& points, std::vector<Answer>& out,
>             double& kernel, double& total, std::string& why);
>
> }  // namespace fg::trial
> ```
<!-- context:end -->

## Connections
- [[Answer_2]] - `contains` [EXTRACTED]
- [[Node_2]] - `contains` [EXTRACTED]
- [[Part_1]] - `contains` [EXTRACTED]
- [[Piece_1]] - `contains` [EXTRACTED]
- [[Query]] - `contains` [EXTRACTED]
- [[Side]] - `contains` [EXTRACTED]
- [[SideNode]] - `contains` [EXTRACTED]
- [[cstddef]] - `imports` [EXTRACTED]
- [[cstdint]] - `imports` [EXTRACTED]
- [[freeform_trial.cpp]] - `imports` [EXTRACTED]
- [[freeform_trial.cpp_1]] - `imports` [EXTRACTED]
- [[freeform_trial.cu]] - `imports` [EXTRACTED]
- [[string_148]] - `imports` [EXTRACTED]
- [[vec.h]] - `imports` [EXTRACTED]
- [[vector_167]] - `imports` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_92
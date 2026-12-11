---
source_file: "include/fieldgeom/brep/brick_math.h"
type: "code"
community: "Community 140"
location: "L1"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_140
---

# brick_math.h

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

File [include/fieldgeom/brep/brick_math.h](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/brep/brick_math.h) · 43 lines

Recent commits:

- 2026-12-08 · `74dccfc78` · brep, gpu: freeform faces in the bricks, answered whole on the GPU (in progress)

Opening comment:

```cpp
// Sign convention: NEGATIVE inside (union = min). Units: millimetres.
//
// The float32 arithmetic of the bricks. Compiled for the processor and for the graphics card, with
// the same bits on both.
```

> [!abstract]- Full source (43 lines)
> ```cpp
> // Sign convention: NEGATIVE inside (union = min). Units: millimetres.
> //
> // The float32 arithmetic of the bricks. Compiled for the processor and for the graphics card, with
> // the same bits on both.
> #pragma once
>
> #include <cmath>
> #include <cstdint>
> #include <cstring>
>
> #ifdef __CUDACC__
> #define FG_HD __host__ __device__ inline
> #else
> #define FG_HD inline
> #endif
>
> namespace fg::brep::brick {
>
> constexpr float kFar = 1e30F;
>
> struct V3 {
>   float x, y, z;
> };
> FG_HD V3 operator+(V3 a, V3 b) { return {a.x + b.x, a.y + b.y, a.z + b.z}; }
> FG_HD V3 operator-(V3 a, V3 b) { return {a.x - b.x, a.y - b.y, a.z - b.z}; }
> FG_HD V3 operator*(float s, V3 a) { return {s * a.x, s * a.y, s * a.z}; }
> FG_HD float dot(V3 a, V3 b) { return a.x * b.x + a.y * b.y + a.z * b.z; }
> FG_HD V3 cross(V3 a, V3 b) {
>   return {a.y * b.z - a.z * b.y, a.z * b.x - a.x * b.z, a.x * b.y - a.y * b.x};
> }
> FG_HD float root(float x) { return sqrtf(x); }
> FG_HD float norm(V3 a) { return root(dot(a, a)); }
> FG_HD float size(float x) { return x < 0.0F ? -x : x; }
> FG_HD float smaller(float a, float b) { return a < b ? a : b; }
> FG_HD float larger(float a, float b) { return a < b ? b : a; }
> FG_HD V3 v3(const float* v) { return {v[0], v[1], v[2]}; }
> FG_HD std::uint32_t word(const float* v) {
>   std::uint32_t w;
>   std::memcpy(&w, v, 4);
>   return w;
> }
>
> }  // namespace fg::brep::brick
> ```
<!-- context:end -->

## Connections
- [[V3]] - `contains` [EXTRACTED]
- [[brick_patch.h]] - `imports` [EXTRACTED]
- [[cmath]] - `imports` [EXTRACTED]
- [[cross()_1]] - `contains` [EXTRACTED]
- [[cstdint]] - `imports` [EXTRACTED]
- [[cstring]] - `imports` [EXTRACTED]
- [[dot()_1]] - `contains` [EXTRACTED]
- [[larger()]] - `contains` [EXTRACTED]
- [[norm()_1]] - `contains` [EXTRACTED]
- [[operator+()_1]] - `contains` [EXTRACTED]
- [[root()_1]] - `contains` [EXTRACTED]
- [[size()]] - `contains` [EXTRACTED]
- [[smaller()]] - `contains` [EXTRACTED]
- [[stduint32_t word()]] - `contains` [EXTRACTED]
- [[v3()]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_140
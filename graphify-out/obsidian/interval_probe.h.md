---
source_file: "include/fieldgeom/gpu/interval_probe.h"
type: "code"
community: "Community 344"
location: "L1"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_344
---

# interval_probe.h

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

File [include/fieldgeom/gpu/interval_probe.h](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/gpu/interval_probe.h) · 26 lines

Recent commits:

- 2026-12-11 · `1777200ea` · Phase 1 up to Gate 1: steps 1 to 7, shapes in Python, viewer sizes, five planned steps

Opening comment:

```cpp
// Sign convention: NEGATIVE inside (union = min). Units: millimetres.
//
// fieldgeom/core/interval_math.h, run on the GPU: the way a test sees what the device's directed
// rounding gives. Nothing of the engine's own answers goes through here.
```

> [!abstract]- Full source (26 lines)
> ```cpp
> // Sign convention: NEGATIVE inside (union = min). Units: millimetres.
> //
> // fieldgeom/core/interval_math.h, run on the GPU: the way a test sees what the device's directed
> // rounding gives. Nothing of the engine's own answers goes through here.
> #pragma once
>
> #include <cstdint>
> #include <span>
> #include <string>
>
> #include "fieldgeom/core/interval_math.h"
>
> namespace fg::gpu {
>
> enum class IntervalOp : std::uint32_t { Add = 0, Sub = 1, Mul = 2, Div = 3, Sqrt = 4 };
>
> // out[i] = op(a[i], b[i]), worked out on the GPU. Sqrt reads a only. The three lists are of one
> // length. False, with `why`: there is no GPU, or it failed.
> bool interval_probe(IntervalOp op, std::span<const Bounds<float>> a,
>                     std::span<const Bounds<float>> b, std::span<Bounds<float>> out,
>                     std::string& why, int device = 0);
> bool interval_probe(IntervalOp op, std::span<const Bounds<double>> a,
>                     std::span<const Bounds<double>> b, std::span<Bounds<double>> out,
>                     std::string& why, int device = 0);
>
> }  // namespace fg::gpu
> ```
<!-- context:end -->

## Connections
- [[IntervalOp]] - `contains` [EXTRACTED]
- [[brick_engine.cu]] - `imports` [EXTRACTED]
- [[brick_engine_none.cpp]] - `imports` [EXTRACTED]
- [[cstdint]] - `imports` [EXTRACTED]
- [[interval_math.h]] - `imports` [EXTRACTED]
- [[interval_math_test.cpp]] - `imports` [EXTRACTED]
- [[span_37]] - `imports` [EXTRACTED]
- [[string_122]] - `imports` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_344
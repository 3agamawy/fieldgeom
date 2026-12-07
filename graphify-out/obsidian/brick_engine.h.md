---
source_file: "include/fieldgeom/gpu/brick_engine.h"
type: "code"
community: "Community 87"
location: "L1"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_87
---

# brick_engine.h

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

File [include/fieldgeom/gpu/brick_engine.h](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/gpu/brick_engine.h) · 37 lines

Recent commits:

- 2026-12-07 · `e0c3e662` · bricks: one solid as float32 cells with a stated error, on the processor and on the graphics card

Opening comment:

```cpp
// Sign convention: NEGATIVE inside (union = min). Units: millimetres.
//
// The bricks of an imported solid on the graphics card (docs/ARCHITECTURE.md, sections 7.5 and 11).
// It runs the same kernel as brep::evaluate and gives the same bits. No CUDA header is needed to
// use it, and without the toolkit it still builds: create() then returns null and says why.
```

> [!abstract]- Full source (37 lines)
> ```cpp
> // Sign convention: NEGATIVE inside (union = min). Units: millimetres.
> //
> // The bricks of an imported solid on the graphics card (docs/ARCHITECTURE.md, sections 7.5 and 11).
> // It runs the same kernel as brep::evaluate and gives the same bits. No CUDA header is needed to
> // use it, and without the toolkit it still builds: create() then returns null and says why.
> #pragma once
>
> #include <cstddef>
> #include <memory>
> #include <span>
> #include <string>
>
> #include "fieldgeom/brep/bricks.h"
> #include "fieldgeom/core/vec.h"
>
> namespace fg::gpu {
>
> struct BrickTimes {
>   double kernel = 0.0;  // seconds on the card
>   double total = 0.0;   // seconds with both transfers
> };
>
> class BrickEngine {
>  public:
>   static std::unique_ptr<BrickEngine> create(const brep::Bricks& bricks, std::string& why);
>   virtual ~BrickEngine() = default;
>   virtual std::string device() const = 0;
>   // As brep::evaluate. False: the card failed, and `why` says how. Then `out` means nothing.
>   virtual bool evaluate(std::span<const Vec3> points, std::span<brep::brick::Answer> out,
>                         BrickTimes& times, std::string& why) = 0;
> };
>
> // Memory the card reads and writes without a copy in between. Null when there is none.
> void* pinned(std::size_t bytes);
> void unpin(void* memory);
>
> }  // namespace fg::gpu
> ```
<!-- context:end -->

## Connections
- [[BrickEngine]] - `contains` [EXTRACTED]
- [[BrickTimes]] - `contains` [EXTRACTED]
- [[brick_engine.cu]] - `imports` [EXTRACTED]
- [[brick_engine_none.cpp]] - `imports` [EXTRACTED]
- [[bricks.h]] - `imports` [EXTRACTED]
- [[bricks_test.cpp]] - `imports` [EXTRACTED]
- [[cstddef]] - `imports` [EXTRACTED]
- [[memory_1]] - `imports` [EXTRACTED]
- [[span_18]] - `imports` [EXTRACTED]
- [[speed_check.cpp]] - `imports` [EXTRACTED]
- [[string_73]] - `imports` [EXTRACTED]
- [[vec.h]] - `imports` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_87
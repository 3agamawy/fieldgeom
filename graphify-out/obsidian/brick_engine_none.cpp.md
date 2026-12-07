---
source_file: "src/gpu/brick_engine_none.cpp"
type: "code"
community: "Community 202"
location: "L1"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_202
---

# brick_engine_none.cpp

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

File [src/gpu/brick_engine_none.cpp](vscode://file/C:/Users/3agamawy/fieldgeom/src/gpu/brick_engine_none.cpp) · 18 lines

Recent commits:

- 2026-12-07 · `91951d36` · bricks: built level by level in small steps, on the processor or on the graphics card
- 2026-12-07 · `e0c3e662` · bricks: one solid as float32 cells with a stated error, on the processor and on the graphics card

Opening comment:

```cpp
// Built in place of brick_engine.cu when there is no CUDA toolkit.
```

> [!abstract]- Full source (18 lines)
> ```cpp
> // Built in place of brick_engine.cu when there is no CUDA toolkit.
> #include "fieldgeom/gpu/brick_engine.h"
>
> namespace fg::gpu {
>
> std::unique_ptr<BrickEngine> BrickEngine::create(const brep::Bricks&, std::string& why) {
>   why = "built without the CUDA toolkit";
>   return nullptr;
> }
> std::unique_ptr<BrickEngine> BrickEngine::build(const brep::brick::Tables&, double&,
>                                                 std::string& why) {
>   why = "built without the CUDA toolkit";
>   return nullptr;
> }
> void* pinned(std::size_t) { return nullptr; }
> void unpin(void*) {}
>
> }  // namespace fg::gpu
> ```
<!-- context:end -->

## Connections
- [[BrickEnginebuild()]] - `contains` [EXTRACTED]
- [[BrickEnginecreate()_1]] - `contains` [EXTRACTED]
- [[brick_engine.h]] - `imports` [EXTRACTED]
- [[pinned()_1]] - `contains` [EXTRACTED]
- [[unpin()_1]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_202
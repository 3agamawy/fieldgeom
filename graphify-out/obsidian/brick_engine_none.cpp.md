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

File [src/gpu/brick_engine_none.cpp](vscode://file/C:/Users/3agamawy/fieldgeom/src/gpu/brick_engine_none.cpp) · 31 lines

Recent commits:

- 2026-12-09 · `a59d23999` · Take the bricks to the GPU a part of space at a time
- 2026-12-07 · `6a9ea8b64` · The formula of a design runs on the GPU, many designs at once
- 2026-12-07 · `7bd63ef99` · bricks: several solids answered as one, and a second look in float64
- 2026-12-07 · `c74b6f08b` · gpu: scores of simulated motions, worked out on one or several cards
- 2026-12-07 · `91951d363` · bricks: built level by level in small steps, on the processor or on the graphics card
- 2026-12-07 · `e0c3e662c` · bricks: one solid as float32 cells with a stated error, on the processor and on the graphics card

Opening comment:

```cpp
// Built in place of brick_engine.cu when there is no CUDA toolkit.
```

> [!abstract]- Full source (31 lines)
> ```cpp
> // Built in place of brick_engine.cu when there is no CUDA toolkit.
> #include "fieldgeom/gpu/brick_engine.h"
>
> namespace fg::gpu {
>
> std::unique_ptr<BrickEngine> BrickEngine::create(const brep::Bricks&, std::string& why, int,
>                                                  std::size_t) {
>   why = "built without the CUDA toolkit";
>   return nullptr;
> }
> std::unique_ptr<BrickEngine> BrickEngine::build(const brep::brick::Tables&, double&,
>                                                 std::string& why, int, std::size_t) {
>   why = "built without the CUDA toolkit";
>   return nullptr;
> }
> std::unique_ptr<BrickEngine> BrickEngine::empty(std::string& why, int) {
>   why = "built without the CUDA toolkit";
>   return nullptr;
> }
> std::unique_ptr<BrickEngine> BrickEngine::join(std::vector<std::shared_ptr<BrickEngine>>,
>                                                std::span<const Place>, std::string& why) {
>   why = "built without the CUDA toolkit";
>   return nullptr;
> }
> int devices() { return 0; }
> std::size_t free_memory(int) { return 0; }
> bool short_of_memory(const std::string&) { return false; }
> void* pinned(std::size_t) { return nullptr; }
> void unpin(void*) {}
>
> }  // namespace fg::gpu
> ```
<!-- context:end -->

## Connections
- [[BrickEnginebuild()]] - `contains` [EXTRACTED]
- [[BrickEnginecreate()]] - `contains` [EXTRACTED]
- [[BrickEngineempty()]] - `contains` [EXTRACTED]
- [[BrickEnginejoin()]] - `contains` [EXTRACTED]
- [[brick_engine.h]] - `imports` [EXTRACTED]
- [[devices()_1]] - `contains` [EXTRACTED]
- [[free_memory()_1]] - `contains` [EXTRACTED]
- [[pinned()_1]] - `contains` [EXTRACTED]
- [[short_of_memory()_1]] - `contains` [EXTRACTED]
- [[unpin()]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_202
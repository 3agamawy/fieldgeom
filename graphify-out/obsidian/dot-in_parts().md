---
source_file: "src/api/gpu_evaluator.h"
type: "code"
community: "Community 200"
location: "L52"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_200
---

# .in_parts()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::api::GpuEvaluator::in_parts` · in [[gpu_evaluator.h]] · [src/api/gpu_evaluator.h:52](vscode://file/C:/Users/3agamawy/fieldgeom/src/api/gpu_evaluator.h:52)

```cpp
  static std::shared_ptr<GpuEvaluator> in_parts(std::shared_ptr<const compile::Program> program,
                                                const brep::BrickOptions& options,
                                                std::size_t limit, std::string& why,
                                                std::uint64_t& needed);
```

Defined at [src/api/gpu_evaluator.cpp:143](vscode://file/C:/Users/3agamawy/fieldgeom/src/api/gpu_evaluator.cpp:143):

```cpp
// The bricks of one solid where it was read, built here and taken to the card a part of space at a
// time. A part answers its points with the bits the whole would give, and the whole answers here
// what a part leaves (brep::split_bricks()), so nothing depends on the parts.
std::shared_ptr<GpuEvaluator> GpuEvaluator::in_parts(
    std::shared_ptr<const compile::Program> program, const brep::BrickOptions& options,
    std::size_t limit, std::string& why, std::uint64_t& needed) {
  const auto whole = brep::build_bricks(program->face_sets[0], options);
  if (whole == nullptr || whole->tables == nullptr) {
    why = "a solid is not closed, or has a face without a box";
    return nullptr;
  }
  // The smallest number of parts whose largest fits beside the tables, with room for the points.
  // Twice over: the card's memory is taken in pieces of whole powers of two.
  const std::size_t tables = table_bytes(*whole->tables);
  const std::size_t points = std::max<std::size_t>(std::size_t{1} << 20, limit / 8);
  int level = 0;
  std::size_t largest = 0;
  std::size_t all = 0;
  std::size_t least = 0;  // the limit the finest cut tried would need
  for (int l = 1; l <= std::min(4, whole->shape.grid_level) && level == 0; ++l) {
    const std::vector<std::size_t> bytes = brep::part_bytes(*whole, l);
    if (bytes.empty()) {
      why = "the bricks could not be cut into parts of space";
      return nullptr;
    }
    largest = *std::max_element(bytes.begin(), bytes.end());
    const std::size_t base = 2 * (tables + largest);  // and the points, an eighth of the limit
    least = std::max(base + (std::size_t{1} << 20), base + base / 7 + 1);
    if (2 * (tables + largest) + points <= limit) {
      level = l;
      for (const std::size_t b : bytes) all += b;
    }
  }
  if (level == 0) {
    why = "not even a part of the bricks fits in the memory of the graphics card";
    needed = least;
    return nullptr;
  }
  std::shared_ptr<GpuEvaluator> out(new GpuEvaluator());
  Impl& o = *out->impl_;
  o.card = gpu::BrickEngine::create(brep::part_bricks(*whole, level, 0), why, 0, limit);
  if (o.card == nullptr) {
    return nullptr;
  }
  o.whole = whole;
  o.level = level;
  o.parts = std::size_t{1} << (3 * level);
  o.shown = 0;
  o.limit = limit;
  o.use.groups = static_cast<std::uint32_t>(o.parts);
  o.use.memory = tables + all;
  return out;
}
```
<!-- context:end -->

## Connections
- [[dot-make()]] - `calls` [INFERRED]
- [[BrickOptions]] - `references` [EXTRACTED]
- [[GpuEvaluator]] - `method` [EXTRACTED]
- [[Program]] - `references` [EXTRACTED]
- [[gpu_evaluator.cpp]] - `contains` [EXTRACTED]
- [[shared_ptr_16]] - `references` [EXTRACTED]
- [[size_t_20]] - `references` [EXTRACTED]
- [[size_t_21]] - `references` [EXTRACTED]
- [[string_37]] - `references` [EXTRACTED]
- [[table_bytes()]] - `calls` [EXTRACTED]
- [[uint64_t_16]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_200
---
source_file: "include/fieldgeom/view/direct.h"
type: "code"
community: "Community 324"
location: "L97"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_324
---

# DirectView

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::view::DirectView` · in [[direct.h]] · [include/fieldgeom/view/direct.h:97](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/view/direct.h:97)

```cpp
struct DirectView {
  std::uint32_t width = 0;
  std::uint32_t rows = 0;
  // One entry per pixel, row after row from the top.
  std::vector<Hit> hit;
  std::vector<double> t;             // how far along its ray, mm. Meaningless for Hit::None
  std::vector<double> within;        // the surface is no farther from the point than this, mm
  std::vector<Vec3> normal;          // out of the material. Hit::Cut: the normal of the cut
  std::vector<std::uint32_t> patch;  // an index into `patches`, or kNoPatch
  std::vector<eval::PatchId> patches;
  double tolerance = 0.0;  // the one that was used
  // What it took.
  std::uint64_t skipped = 0;   // rays that pass through no full cell: the field was not asked
  std::uint64_t cleared = 0;   // rays that meet nothing by the equations of the pieces
  std::uint64_t by_spans = 0;  // hits whose place came from the equations
  std::uint64_t by_steps = 0;  // hits found step by step
  std::uint64_t on_cut = 0;    // pixels of Hit::Cut
  std::uint64_t away = 0;      // rays that run on the side the cut takes away only
  std::uint64_t asked = 0;     // points the field was asked about
  std::uint32_t rounds = 0;    // batches of points
  bool spans_used = false;     // the design allows spans
  std::string note;            // no picture: why
};
```
<!-- context:end -->

## Connections
- [[dot-compare()]] - `references` [EXTRACTED]
- [[DirectJobImpl]] - `references` [EXTRACTED]
- [[DirectJobview()]] - `references` [EXTRACTED]
- [[Hit_1]] - `references` [EXTRACTED]
- [[PatchId]] - `references` [EXTRACTED]
- [[TEST()_40]] - `references` [EXTRACTED]
- [[Vec3]] - `references` [EXTRACTED]
- [[asked_8]] - `defines` [EXTRACTED]
- [[away]] - `defines` [EXTRACTED]
- [[by_spans]] - `defines` [EXTRACTED]
- [[by_steps]] - `defines` [EXTRACTED]
- [[bytes_of()_1]] - `references` [EXTRACTED]
- [[cleared]] - `defines` [EXTRACTED]
- [[direct.h]] - `contains` [EXTRACTED]
- [[direct_view()]] - `references` [EXTRACTED]
- [[drawn()]] - `references` [EXTRACTED]
- [[hit_3]] - `defines` [EXTRACTED]
- [[judge()]] - `references` [EXTRACTED]
- [[normal_9]] - `defines` [EXTRACTED]
- [[note_5]] - `defines` [EXTRACTED]
- [[on_cut]] - `defines` [EXTRACTED]
- [[patch_9]] - `defines` [EXTRACTED]
- [[patches_4]] - `defines` [EXTRACTED]
- [[rounds_1]] - `defines` [EXTRACTED]
- [[rows_2]] - `defines` [EXTRACTED]
- [[skipped]] - `defines` [EXTRACTED]
- [[spans_used]] - `defines` [EXTRACTED]
- [[string_91]] - `references` [EXTRACTED]
- [[t_9]] - `defines` [EXTRACTED]
- [[tolerance_6]] - `defines` [EXTRACTED]
- [[uint32_t_88]] - `references` [EXTRACTED]
- [[uint64_t_50]] - `references` [EXTRACTED]
- [[vector_122]] - `references` [EXTRACTED]
- [[width_1]] - `defines` [EXTRACTED]
- [[within_1]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_324
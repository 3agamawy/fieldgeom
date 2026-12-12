---
source_file: "src/view/direct.cpp"
type: "code"
community: "Community 345"
location: "L111"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_345
---

# Walker

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[direct.cpp]] · [src/view/direct.cpp:111](vscode://file/C:/Users/3agamawy/fieldgeom/src/view/direct.cpp:111)

```cpp
struct Walker {
  std::uint32_t pixel = 0;
  Ray ray;
  Mode mode = Mode::March;
  double start = 0.0;     // where the ray enters its first full cell
  double t = 0.0;         // where the field is asked next
  double leave = 0.0;     // the end of the run of full cells it is in
  double outside = -1.0;  // the last place that was certainly outside. Below 0: none yet
  double lo = 0.0;
  double hi = 0.0;
  bool lo_outside = false;
  double entry = 0.0;  // SpanOut, SpanIn: what the equations gave
  eval::Sample kept;   // SpanOut: the answer just before the entry
  std::uint32_t steps = 0;
  bool from_spans = false;
  double from = 0.0;  // where the ray enters the side of the cut that is kept
  double to = kInf;   // ... and where it leaves it
};
```
<!-- context:end -->

## Connections
- [[Mode_1]] - `references` [EXTRACTED]
- [[Ray_4]] - `references` [EXTRACTED]
- [[Sample_30]] - `references` [EXTRACTED]
- [[direct.cpp]] - `contains` [EXTRACTED]
- [[entry]] - `defines` [EXTRACTED]
- [[from_8]] - `defines` [EXTRACTED]
- [[from_spans]] - `defines` [EXTRACTED]
- [[hi_22]] - `defines` [EXTRACTED]
- [[kept_7]] - `defines` [EXTRACTED]
- [[leave]] - `defines` [EXTRACTED]
- [[lo_23]] - `defines` [EXTRACTED]
- [[lo_outside]] - `defines` [EXTRACTED]
- [[mode_2]] - `defines` [EXTRACTED]
- [[outside_3]] - `defines` [EXTRACTED]
- [[pixel]] - `defines` [EXTRACTED]
- [[ray_5]] - `defines` [EXTRACTED]
- [[start]] - `defines` [EXTRACTED]
- [[steps_5]] - `defines` [EXTRACTED]
- [[t_10]] - `defines` [EXTRACTED]
- [[to_7]] - `defines` [EXTRACTED]
- [[uint32_t_75]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_345
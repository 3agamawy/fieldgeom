---
source_file: "include/fieldgeom/prim/formula.h"
type: "code"
community: "Community 163"
location: "L101"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_163
---

# step_at()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[primformula.h]] · [include/fieldgeom/prim/formula.h:101](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/prim/formula.h:101)

```cpp
// The GPU keeps what it reads this way at hand.
FG_HOT Step step_at(const View& v, std::uint32_t i) {
#ifdef __CUDA_ARCH__
  Step s;
  const float4* from = reinterpret_cast<const float4*>(v.steps + i);
  float4* to = reinterpret_cast<float4*>(&s);
  for (int k = 0; k < 4; ++k) {
    to[k] = __ldg(from + k);
  }
  if (s.upright == 0U) {
    for (int k = 4; k < 7; ++k) {
      to[k] = __ldg(from + k);
    }
  }
  return s;
#else
  return v.steps[i];
#endif
}
```
<!-- context:end -->

## Connections
- [[FG_HOT_1]] - `references` [EXTRACTED]
- [[View_1]] - `references` [EXTRACTED]
- [[active_in()]] - `calls` [EXTRACTED]
- [[close_look()]] - `calls` [EXTRACTED]
- [[finish()]] - `calls` [EXTRACTED]
- [[in_space()]] - `calls` [EXTRACTED]
- [[primformula.h]] - `contains` [EXTRACTED]
- [[rim_look()]] - `calls` [EXTRACTED]
- [[run()_3]] - `calls` [EXTRACTED]
- [[uint32_t_37]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_163
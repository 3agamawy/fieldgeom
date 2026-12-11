---
source_file: "include/fieldgeom/brep/brick_scene.h"
type: "code"
community: "Community 223"
location: "L169"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_223
---

# answer_at()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[brick_scene.h]] · [include/fieldgeom/brep/brick_scene.h:169](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/brep/brick_scene.h:169)

```cpp
// First without the second look, and then with it where that gave no answer.
inline Answer answer_at(const Placed* solids, std::uint32_t count, double px, double py,
                        double pz) {
  const Answer a = lookup<false>(solids, count, px, py, pz);
  return a.state == kAskReference ? lookup<true>(solids, count, px, py, pz) : a;
}
```
<!-- context:end -->

## Connections
- [[Answer_5]] - `references` [EXTRACTED]
- [[Placed_2]] - `references` [EXTRACTED]
- [[brick_scene.h]] - `contains` [EXTRACTED]
- [[lookup()]] - `calls` [EXTRACTED]
- [[uint32_t_42]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_223
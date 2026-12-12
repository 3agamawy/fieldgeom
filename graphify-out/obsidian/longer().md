---
source_file: "src/brep/patch_math.h"
type: "code"
community: "Community 153"
location: "L175"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_153
---

# longer()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[patch_math.h]] · [src/brep/patch_math.h:175](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/patch_math.h:175)

```cpp
// Is the patch longer in u (0) or in v (1)?
inline int longer(const Control* c, int du, int dv) {
  double long_u = 0.0;
  double long_v = 0.0;
  const int row = dv + 1;
  for (int j = 0; j <= dv; j += dv) {
    double sum = 0.0;
    for (int i = 0; i < du; ++i) {
      sum += norm(place(c[(i + 1) * row + j]) - place(c[i * row + j]));
    }
    long_u = std::max(long_u, sum);
  }
  for (int i = 0; i <= du; i += du) {
    double sum = 0.0;
    for (int j = 0; j < dv; ++j) {
      sum += norm(place(c[i * row + j + 1]) - place(c[i * row + j]));
    }
    long_v = std::max(long_v, sum);
  }
  return long_u >= long_v ? 0 : 1;
}
```
<!-- context:end -->

## Connections
- [[Control]] - `references` [EXTRACTED]
- [[patch_math.h]] - `contains` [EXTRACTED]
- [[place()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_153
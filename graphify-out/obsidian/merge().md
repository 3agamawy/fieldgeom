---
source_file: "include/fieldgeom/brep/brick_score.h"
type: "code"
community: "Community 111"
location: "L449"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_111
---

# merge()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[brick_score.h]] · [include/fieldgeom/brep/brick_score.h:449](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/brep/brick_score.h:449)

```cpp
FG_HD void merge(Score& a, const Score& b) {
  const float at_least = smaller(a.at_least, b.at_least);
  const std::uint32_t gouging = a.gouging + b.gouging;
  const std::uint32_t unsure = a.unsure + b.unsure;
  a = nearer(b, a) ? b : a;
  a.at_least = at_least;
  a.gouging = gouging;
  a.unsure = unsure;
}
```
<!-- context:end -->

## Connections
- [[dot-score()_1]] - `calls` [INFERRED]
- [[FG_HD_1]] - `references` [EXTRACTED]
- [[Score]] - `references` [EXTRACTED]
- [[TEST()_23]] - `calls` [INFERRED]
- [[brick_score.h]] - `contains` [EXTRACTED]
- [[nearer()]] - `calls` [EXTRACTED]
- [[smaller()]] - `calls` [INFERRED]

#graphify/code #graphify/EXTRACTED #community/Community_111
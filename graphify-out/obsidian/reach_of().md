---
source_file: "include/fieldgeom/brep/brick_score.h"
type: "code"
community: "Community 251"
location: "L76"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_251
---

# reach_of()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[brick_score.h]] · [include/fieldgeom/brep/brick_score.h:76](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/brep/brick_score.h:76)

```cpp
// How far the balls reach from the origin of the body, at most.
inline float reach_of(std::span<const Ball> body) {
  float most = 0.0F;
  for (const Ball& b : body) {
    most = larger(most, norm(V3{b.x, b.y, b.z}) + b.radius);
  }
  return 1.00001F * most;
}
```
<!-- context:end -->

## Connections
- [[Ball]] - `references` [EXTRACTED]
- [[brick_score.h]] - `contains` [EXTRACTED]
- [[larger()]] - `calls` [INFERRED]
- [[norm()_2]] - `calls` [INFERRED]
- [[span_18]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_251
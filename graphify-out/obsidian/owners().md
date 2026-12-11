---
source_file: "include/fieldgeom/brep/brick_tree.h"
type: "code"
community: "Community 66"
location: "L425"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_66
---

# owners()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[brick_tree.h]] · [include/fieldgeom/brep/brick_tree.h:425](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/brep/brick_tree.h:425)

```cpp
// For every part, which of the n lists it belongs to. `first` is what scan() made.
template <class Exec>
void owners(Exec& run, const u32* first, u32 n, u32* out) {
  run(n, [=] FG_STEP(u32 i) {
    for (u32 k = first[i]; k < first[i + 1]; ++k) {
      out[k] = i;
    }
  });
}
```
<!-- context:end -->

## Connections
- [[brick_tree.h]] - `contains` [EXTRACTED]
- [[grow()_2]] - `calls` [EXTRACTED]
- [[u32]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_66
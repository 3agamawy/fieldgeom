---
source_file: "include/fieldgeom/brep/brick_tree.h"
type: "code"
community: "Community 66"
location: "L394"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_66
---

# scan()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[brick_tree.h]] · [include/fieldgeom/brep/brick_tree.h:394](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/brep/brick_tree.h:394)

```cpp
// Turns n counts into places, with the total in the last of n + 1, and returns the total.
template <class Exec>
u32 scan(Exec& run, u32* v, u32 n) {
  constexpr u32 kBlock = 256;
  const u32 blocks = n / kBlock + 1;
  typename Exec::template Array<u32> sums(run);
  u32* s = nullptr;
  if (blocks > 1) {
    sums.resize(blocks + 1);
    s = sums.data();
    run(blocks, [=] FG_STEP(u32 b) {
      u32 sum = 0;
      for (u32 i = b * kBlock; i < (b + 1) * kBlock && i < n; ++i) {
        sum += v[i];
      }
      s[b] = sum;
    });
    scan(run, s, blocks);
  }
  run(blocks, [=] FG_STEP(u32 b) {
    u32 sum = s != nullptr ? s[b] : 0U;
    for (u32 i = b * kBlock; i < (b + 1) * kBlock && i <= n; ++i) {
      const u32 x = i < n ? v[i] : 0U;
      v[i] = sum;
      sum += x;
    }
  });
  return run.read(v + n);
}
```
<!-- context:end -->

## Connections
- [[brick_tree.h]] - `contains` [EXTRACTED]
- [[grow()_1]] - `calls` [EXTRACTED]
- [[scan()]] - `calls` [EXTRACTED]
- [[sides()_1]] - `calls` [EXTRACTED]
- [[u32]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_66
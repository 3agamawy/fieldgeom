---
source_file: "include/fieldgeom/brep/brick_tree.h"
type: "code"
community: "Community 67"
location: "L281"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_67
---

# .write()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::brep::brick::Batch::write` · in [[brick_tree.h]] · [include/fieldgeom/brep/brick_tree.h:281](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/brep/brick_tree.h:281)

```cpp
  // Writes the list of a child, or only counts (to == nullptr). False: it is too long.
  FG_HD bool write(u32 child, float* to, Writer& w) const {
    w.parts = exact;
    w.c = centre_of(plan, place[child]);
    w.H = corner_of(plan, place[child].level);
    w.D = cell[child].upper + 2.0 * w.H + plan.eps;
    w.eps = plan.eps;
    w.out.to = to;
    w.begin();
    const u32 f0 = faces_from(child);
    const u32 f1 = faces_from(child + 1);
    // The nearest few faces first: the kernel then skips most of the others.
    constexpr u32 kFirst = 8;
    u32 first[kFirst];
    u32 firsts = 0;
    const auto taken = [&](u32 k) {
      for (u32 j = 0; j < firsts; ++j) {
        if (first[j] == k) {
          return true;
        }
      }
      return false;
    };
    const auto one = [&](u32 k) {
      const bool in = (new_face[k] & kInBit) != 0U;
      return w.face(new_face[k] & ~kInBit, new_vote + new_vote0[k],
                    in ? 0U : new_vote0[k + 1] - new_vote0[k], new_limit[k]);
    };
    while (firsts < kFirst && firsts < f1 - f0) {
      u32 best = f1;
      for (u32 k = f0; k < f1; ++k) {
        if ((best == f1 || new_lower[k] < new_lower[best]) && !taken(k)) {
          best = k;
        }
      }
      first[firsts++] = best;
      if (!one(best)) {
        return false;
      }
    }
    for (u32 k = f0; k < f1; ++k) {
      if (!taken(k) && !one(k)) {
        return false;
      }
    }
    for (u32 k = uses_from(child); k < uses_from(child + 1); ++k) {
      w.entry(new_use[k]);
    }
    w.error *= 1.0 + 1e-3;
    return true;
  }
```
<!-- context:end -->

## Connections
- [[dot-decide()]] - `calls` [EXTRACTED]
- [[dot-faces_from()]] - `calls` [EXTRACTED]
- [[dot-uses_from()]] - `calls` [EXTRACTED]
- [[Batch]] - `method` [EXTRACTED]
- [[FG_HD_6]] - `references` [EXTRACTED]
- [[FG_HD_7]] - `references` [EXTRACTED]
- [[Writer_2]] - `references` [EXTRACTED]
- [[centre_of()]] - `calls` [EXTRACTED]
- [[corner_of()]] - `calls` [EXTRACTED]
- [[grow()_1]] - `calls` [INFERRED]
- [[u32]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_67
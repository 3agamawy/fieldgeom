---
source_file: "include/fieldgeom/brep/brick_tree.h"
type: "code"
community: "Community 67"
location: "L332"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_67
---

# .decide()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::brep::brick::Batch::decide` · in [[brick_tree.h]] · [include/fieldgeom/brep/brick_tree.h:332](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/brep/brick_tree.h:332)

```cpp
  FG_HD Fate decide(u32 child, bool full) const {
    const u32 level = place[child].level;
    const double h = corner_of(plan, level);
    // Far from the solid the error comes from the distance itself, and splitting does not help.
    const double far = cell[child].upper - 2.0 * h;
    const double most_error = most(plan.most_error, plan.far_error * far);
    const bool too_far = distance_error(0.0, far, 0.0) > most_error;
    const bool may = static_cast<int>(level) < plan.deepest && !full && !too_far;
    // Splitting makes eight cells out of one, and is worth that only where enough points fall
    // into the cell and have enough work there. The shares of one level add up to its mean work,
    // so no level splits more than (mean work) / worth cells.
    double share = 1.0;
    for (u32 k = 0; k < level; ++k) {
      share *= 0.125;
    }
    const auto split = [&](double work) {
      return may && work > plan.entries && work * share > plan.worth;
    };
    const u32 size =
        faces_from(child + 1) - faces_from(child) + uses_from(child + 1) - uses_from(child);
    Fate o{1, 0, 0, kOpen, 0.0F};
    if (size > 96U && split(size)) {
      return o;
    }
    Writer w{};
    const bool written = size < 4000U && write(child, nullptr, w);
    const bool good = written && w.error <= most_error;
    // What a point of the reference costs, when one entry costs 1. Measured on 12 threads: about
    // 5 us against 5 ns.
    if (split(good ? static_cast<double>(w.cost) : 1000.0)) {
      return o;
    }
    o.split = 0;
    o.words = good ? w.out.size : 0U;
    o.count = good ? w.count : level;
    o.side = good ? kOpen : kAllRedo;
    o.error = good ? static_cast<float>(w.error) * 1.000001F : (written ? 2.0F : 1.0F);
    return o;
  }
```
<!-- context:end -->

## Connections
- [[dot-faces_from()]] - `calls` [EXTRACTED]
- [[dot-uses_from()]] - `calls` [EXTRACTED]
- [[dot-write()_3]] - `calls` [EXTRACTED]
- [[Batch]] - `method` [EXTRACTED]
- [[FG_HD_6]] - `references` [EXTRACTED]
- [[FG_HD_7]] - `references` [EXTRACTED]
- [[corner_of()]] - `calls` [EXTRACTED]
- [[distance_error()]] - `calls` [INFERRED]
- [[grow()_1]] - `calls` [INFERRED]
- [[most()]] - `calls` [INFERRED]
- [[u32]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_67
---
source_file: "include/fieldgeom/prim/formula.h"
type: "code"
community: "Community 211"
location: "L589"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_211
---

# run()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[primformula.h]] · [include/fieldgeom/prim/formula.h:589](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/prim/formula.h:589)

```cpp
// Runs the steps at one point, for a Slot or a Hint.
template <class T>
FG_HD void run(const View& v, const Point& p, T& now) {
  T waiting[kDepth];
  int depth = 0;
  for (std::uint32_t i = 0; i < v.count; ++i) {
    const Step s = step_at(v, i);
    T b;
    if (s.op <= kMaxLeaf) {
      read(b, s, i, p);
      if (s.op == kLoad) {
        if (i != 0U) {
          waiting[depth++] = now;
        }
        now = b;
        continue;
      }
    } else if (s.op == kOffset) {
      now = grown(now, s.k[0], s.k[1]);
      continue;
    } else {
      b = now;
      now = waiting[--depth];
    }
    now = s.op == kMinLeaf || s.op == kMinTop ? least(now, b) : greatest(now, b);
  }
}
```
<!-- context:end -->

## Connections
- [[FG_HD_2]] - `references` [EXTRACTED]
- [[Point]] - `references` [EXTRACTED]
- [[View_1]] - `references` [EXTRACTED]
- [[evaluate()_1]] - `calls` [EXTRACTED]
- [[finish()]] - `calls` [EXTRACTED]
- [[greatest()]] - `calls` [EXTRACTED]
- [[grown()_1]] - `calls` [EXTRACTED]
- [[least()_2]] - `calls` [EXTRACTED]
- [[primformula.h]] - `contains` [EXTRACTED]
- [[read()_1]] - `calls` [EXTRACTED]
- [[run()_2]] - `calls` [EXTRACTED]
- [[step_at()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_211
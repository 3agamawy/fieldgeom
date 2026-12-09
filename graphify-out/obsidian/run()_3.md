---
source_file: "include/fieldgeom/prim/formula.h"
type: "code"
community: "Community 163"
location: "L724"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_163
---

# run()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[primformula.h]] · [include/fieldgeom/prim/formula.h:724](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/prim/formula.h:724)

```cpp
// Runs the steps at one point, for a Slot or a Hint.
template <class T>
FG_HOT void run(const View& v, const Point& p, const Active& active, T& now) {
  T waiting[kDepth];
  int depth = 0;
  bool first = true;
  std::uint64_t todo = active.run;
  for (std::uint32_t i = 0; v.count > kMostActive ? i < v.count : todo != 0U; ++i) {
    if (v.count <= kMostActive) {
      i = first_bit(todo);
      todo &= todo - 1U;
    }
    const Step s = step_at(v, i);
    T b;
    if (s.op <= kMaxLeaf) {
      read(b, s, i, p);
      if (s.op == kLoad || (i < kMostActive && ((active.load >> i) & 1U) != 0U)) {
        if (!first) {
          waiting[depth++] = now;
        }
        first = false;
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
- [[Active]] - `references` [EXTRACTED]
- [[FG_HOT_1]] - `references` [EXTRACTED]
- [[Point]] - `references` [EXTRACTED]
- [[View_1]] - `references` [EXTRACTED]
- [[all_steps()]] - `calls` [EXTRACTED]
- [[close_look()]] - `calls` [EXTRACTED]
- [[evaluate()_2]] - `calls` [EXTRACTED]
- [[finish()]] - `calls` [EXTRACTED]
- [[greatest()]] - `calls` [EXTRACTED]
- [[grown()_1]] - `calls` [EXTRACTED]
- [[least()_2]] - `calls` [EXTRACTED]
- [[primformula.h]] - `contains` [EXTRACTED]
- [[read()_1]] - `calls` [EXTRACTED]
- [[rim_look()]] - `calls` [EXTRACTED]
- [[run()_3]] - `calls` [EXTRACTED]
- [[step_at()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_163
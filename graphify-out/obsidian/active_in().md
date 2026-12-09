---
source_file: "include/fieldgeom/prim/formula.h"
type: "code"
community: "Community 255"
location: "L666"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_255
---

# active_in()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[primformula.h]] · [include/fieldgeom/prim/formula.h:666](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/prim/formula.h:666)

```cpp
// `in`: the steps that matter in a part of space that holds the ball. `value`: at p.
FG_HOT Active active_in(const View& v, const Point& p, float radius, const Active& in,
                        Plain& value) {
  Active out = in;
  const float wide = 2.001F * radius;
  struct Part {
    float lo, hi;
    std::uint32_t from;  // its first step
  };
  Part waiting[kDepth];
  Part now{};
  int depth = 0;
  bool first = true;
  const auto up_to = [](std::uint32_t i) { return (std::uint64_t{1} << i) - 1U; };
  for (std::uint64_t todo = in.run; todo != 0U; todo &= todo - 1U) {
    const std::uint32_t i = first_bit(todo);
    const Step s = step_at(v, i);
    if (s.op == kOffset) {
      const float e = s.k[1] + 1.8e-7F * (abs_of(now.lo) + abs_of(now.hi) + abs_of(s.k[0]));
      now = {now.lo - s.k[0] - e, now.hi - s.k[0] + e, now.from};
      continue;
    }
    Part b = now;
    const bool leaf = s.op <= kMaxLeaf;
    if (leaf) {
      Plain one{};
      read(one, s, i, p);
      b = {one.lo, one.hi, i};
      if (s.op == kLoad || ((in.load >> i) & 1U) != 0U) {
        if (!first) {
          waiting[depth++] = now;
        }
        first = false;
        now = b;
        continue;
      }
    } else {
      now = waiting[--depth];
    }
    const bool least = s.op == kMinLeaf || s.op == kMinTop;
    const float gap = wide + 2.0F * ((b.hi - b.lo) + (now.hi - now.lo));
    const bool without_b = least ? b.lo - now.hi > gap : now.lo - b.hi > gap;
    const bool without_a = least ? now.lo - b.hi > gap : b.lo - now.hi > gap;
    const std::uint64_t these = leaf ? 0U : std::uint64_t{1} << i;  // the step that joins them
    if (without_b) {
      out.run &= ~(these | (std::uint64_t{1} << i) | (up_to(i) & ~up_to(b.from)));
    } else if (without_a) {
      out.run &= ~(these | (up_to(b.from) & ~up_to(now.from)));
      out.load |= leaf ? std::uint64_t{1} << i : 0U;
    }
    now = {least ? min_of(now.lo, b.lo) : max_of(now.lo, b.lo),
           least ? min_of(now.hi, b.hi) : max_of(now.hi, b.hi), now.from};
  }
  value = {now.lo, now.hi, 0U};
  return out;
}
```
<!-- context:end -->

## Connections
- [[Active]] - `references` [EXTRACTED]
- [[FG_HOT_1]] - `references` [EXTRACTED]
- [[Plain]] - `references` [EXTRACTED]
- [[Point]] - `references` [EXTRACTED]
- [[View_1]] - `references` [EXTRACTED]
- [[abs_of()]] - `calls` [EXTRACTED]
- [[map_cell()]] - `calls` [EXTRACTED]
- [[max_of()]] - `calls` [EXTRACTED]
- [[min_of()]] - `calls` [EXTRACTED]
- [[primformula.h]] - `contains` [EXTRACTED]
- [[read()_1]] - `calls` [EXTRACTED]
- [[step_at()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_255
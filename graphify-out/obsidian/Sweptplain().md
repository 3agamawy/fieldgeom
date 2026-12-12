---
source_file: "src/sweep/sweep.cpp"
type: "code"
community: "Community 40"
location: "L303"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_40
---

# Swept::plain()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::sweep::Swept::plain` · in [[sweep.cpp]] · [src/sweep/sweep.cpp:303](vscode://file/C:/Users/3agamawy/fieldgeom/src/sweep/sweep.cpp:303)

```cpp
Swept::Plain Swept::plain(const IVec3& p, bool cull, bool box) const {
  const SweepMethod& method = linear_move_sweep();
  Plain best;
  best.value = Interval(kInf, kInf);
  for (std::size_t j = 0; j < moves_.size(); ++j) {
    // What the box of the move says at least. Above 0 the point is outside what the move sweeps,
    // where the value is a true distance and so not below the distance to the box.
    const double lb = away(boxes_[j], p);
    if (cull && lb > 0.0 && lb > best.value.hi()) {
      continue;
    }
    const IVec3 q = p - IVec3(moves_[j].from);
    const IVec3& m = spans_[j];
    for (std::size_t k = 0; k < tool_.stages.size(); ++k) {
      Least g;
      if (box) {
        g.value = method.range(tool_.stages[k], q, m);
      } else {
        g = method.eval(tool_.stages[k], q, m);
      }
      const double lo = lb > 0.0 ? std::max(g.value.lo(), lb) : g.value.lo();
      const double hi = std::max(lo, g.value.hi());
      if (hi < best.value.hi()) {
        best.move = static_cast<std::uint32_t>(j);
        best.stage = static_cast<std::uint32_t>(k);
        best.at = g.at;
      }
      best.value = Interval(std::min(best.value.lo(), lo), std::min(best.value.hi(), hi));
    }
  }
  return best;
}
```
<!-- context:end -->

## Connections
- [[dot-eval()_4]] - `calls` [INFERRED]
- [[dot-hi()]] - `calls` [INFERRED]
- [[dot-lo()]] - `calls` [INFERRED]
- [[dot-range()_3]] - `calls` [INFERRED]
- [[IVec3]] - `references` [EXTRACTED]
- [[Plain_5]] - `references` [EXTRACTED]
- [[away()_1]] - `calls` [EXTRACTED]
- [[linear_move_sweep()]] - `calls` [EXTRACTED]
- [[sweep.cpp]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_40
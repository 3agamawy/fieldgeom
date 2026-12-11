---
source_file: "bench/freeform_trial.cpp"
type: "code"
community: "Community 210"
location: "L415"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_210
---

# nearest()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

[bench/freeform_trial.cpp:415](vscode://file/C:/Users/3agamawy/fieldgeom/bench/freeform_trial.cpp:415)

```cpp
// The processor's answer: the nearest of the faces, the one with the nearest box first.
Foot nearest(const std::vector<const PatchFace*>& faces, const fg::trial::Query& query) {
  const Vec3& p = query.at;
  thread_local std::vector<std::pair<double, const PatchFace*>> order;
  order.clear();
  for (const PatchFace* f : faces) {
    order.emplace_back(fg::brep::box_distance(f->box(), p), f);
  }
  std::sort(order.begin(), order.end());
  Foot out{query.edge, query.edge, 0};
  thread_local std::vector<fg::brep::PatchFoot> feet;
  feet.clear();
  for (const auto& [away, f] : order) {
    if (away > out.hi) {
      break;
    }
    feet.push_back(f->nearest(p, out.hi));
    out.hi = std::min(out.hi, feet.back().hi);
  }
  bool first = query.edge > out.hi;
  out.lo = first ? kInf : query.edge;
  for (const fg::brep::PatchFoot& foot : feet) {
    if (foot.lo < kInf && !(foot.lo > out.hi)) {
      out.lo = std::min(out.lo, foot.lo);
      out.side = first || out.side == foot.side ? foot.side : 0;
      first = false;
    }
  }
  return out;
}
```
<!-- context:end -->

## Connections
- [[Foot_3]] - `references` [EXTRACTED]
- [[PatchFace]] - `references` [EXTRACTED]
- [[Query]] - `references` [EXTRACTED]
- [[freeform_trial.cpp]] - `contains` [EXTRACTED]
- [[freeform_trial.cpp_1]] - `contains` [EXTRACTED]
- [[measure()]] - `calls` [EXTRACTED]
- [[nearest()_2]] - `calls` [EXTRACTED]
- [[vector_51]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_210
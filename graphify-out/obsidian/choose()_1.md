---
source_file: "src/view/witness.cpp"
type: "code"
community: "Community 246"
location: "L288"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_246
---

# choose()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[witness.cpp]] · [src/view/witness.cpp:288](vscode://file/C:/Users/3agamawy/fieldgeom/src/view/witness.cpp:288)

```cpp
// Of the lines that were found, the one or the two that cut away the most of the ways on which
// the piece was left (`left`, of unit length). Of those that cut away as much: one line before
// two, then the nearest. Two lines that run nearly the same way are one line.
//
// At a corner of a face this takes the two edges, and not a line through the corner between them.
void choose(Witness& w, const std::vector<End>& found, const std::vector<Vec3>& left) {
  w.ends = {};
  w.ended = 0;
  const auto cuts = [&](const End& e, const Vec3& way) {
    return w.footprint * dot(way, e.along) > e.at;
  };
  const End* one = nullptr;
  const End* two = nullptr;
  int most = -1;
  double nearest = 0.0;
  for (std::size_t i = 0; i < found.size(); ++i) {
    for (std::size_t j = i; j < found.size(); ++j) {
      const End& a = found[i];
      const End& b = found[j];
      if (j != i && dot(a.along, b.along) >= kOneEnd) continue;
      int count = 0;
      for (const Vec3& way : left) count += cuts(a, way) || cuts(b, way);
      const double at = j == i ? a.at : a.at + b.at;
      const bool pair = j != i;
      const bool better = count > most || (count == most && (two != nullptr) && !pair) ||
                          (count == most && (two != nullptr) == pair && at < nearest);
      if (!better) continue;
      most = count;
      nearest = at;
      one = &a;
      two = pair ? &b : nullptr;
    }
  }
  if (one == nullptr) return;
  if (two != nullptr && two->at < one->at) std::swap(one, two);
  w.ends[0] = *one;
  w.ended = 1;
  if (two != nullptr) {
    w.ends[1] = *two;
    w.ended = 2;
  }
}
```
<!-- context:end -->

## Connections
- [[End]] - `references` [EXTRACTED]
- [[Vec3]] - `references` [EXTRACTED]
- [[Witness_4]] - `references` [EXTRACTED]
- [[dot()_5]] - `calls` [INFERRED]
- [[find_ends()]] - `calls` [EXTRACTED]
- [[vector_79]] - `references` [EXTRACTED]
- [[witness.cpp]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_246
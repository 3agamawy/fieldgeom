---
source_file: "src/brep/patch_trim.cpp"
type: "code"
community: "Community 116"
location: "L519"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_116
---

# PatchFace::cut_into_leaves()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::brep::PatchFace::cut_into_leaves` · in [[patch_trim.cpp]] · [src/brep/patch_trim.cpp:519](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/patch_trim.cpp:519)

```cpp
// Cuts every patch into leaves on which the surface is even enough for the proof of patch.cpp to
// hold for points that are not far from it.
void PatchFace::cut_into_leaves() {
  const PatchSurface& s = surface_;
  const auto size = static_cast<std::size_t>(s.size());
  const std::size_t nu = s.ku.size() - 1;
  const std::size_t nv = s.kv.size() - 1;
  struct Open {
    Leaf leaf;
    std::vector<Control> c;
    int depth;
  };
  std::vector<Open> open;
  std::vector<Control> low(size);
  std::vector<Control> high(size);
  for (std::size_t i = 0; i < nu; ++i) {
    for (std::size_t j = 0; j < nv; ++j) {
      const auto from = s.points.begin() + static_cast<std::ptrdiff_t>((i * nv + j) * size);
      Leaf whole;
      whole.u0 = s.ku[i];
      whole.u1 = s.ku[i + 1];
      whole.v0 = s.kv[j];
      whole.v1 = s.kv[j + 1];
      open.push_back({whole, {from, from + static_cast<std::ptrdiff_t>(size)}, 0});
      while (!open.empty()) {
        Open one = std::move(open.back());
        open.pop_back();
        int by = 0;
        if (one.depth >= 12 || leaves_.size() + open.size() > kMostLeaves ||
            uneven(one.c.data(), s.du, s.dv, by) < 0.5) {
          one.leaf.first = static_cast<std::uint32_t>(points_.size());
          points_.insert(points_.end(), one.c.begin(), one.c.end());
          leaves_.push_back(one.leaf);
          continue;
        }
        patch::halve(one.c.data(), s.du, s.dv, by, low.data(), high.data());
        Leaf a = one.leaf;
        Leaf b = one.leaf;
        if (by == 0) {
          a.u1 = b.u0 = 0.5 * (a.u0 + a.u1);
        } else {
          a.v1 = b.v0 = 0.5 * (a.v0 + a.v1);
        }
        open.push_back({b, high, one.depth + 1});
        open.push_back({a, low, one.depth + 1});
      }
    }
  }
}
```
<!-- context:end -->

## Connections
- [[dot-size()_2]] - `calls` [INFERRED]
- [[PatchFace]] - `method` [EXTRACTED]
- [[patch_trim.cpp]] - `contains` [EXTRACTED]
- [[uneven()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_116
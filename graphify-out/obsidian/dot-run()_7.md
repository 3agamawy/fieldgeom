---
source_file: "src/compile/formula_edges.cpp"
type: "code"
community: "Community 28"
location: "L47"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_28
---

# .run()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[formula_edges.cpp]] · [src/compile/formula_edges.cpp:47](vscode://file/C:/Users/3agamawy/fieldgeom/src/compile/formula_edges.cpp:47)

```cpp
  bool run() {
    if (!std::isfinite(norm(box_.hi - box_.lo))) return false;
    size_ = norm(box_.hi - box_.lo);
    middle_ = 0.5 * (box_.lo + box_.hi);
    for (std::uint32_t i = 0; i < formula_.steps.size(); ++i) {
      const f::Step& s = formula_.steps[i];
      if (s.op == f::kOffset) return false;
      if (s.op <= f::kMaxLeaf) add(i);
    }
    const std::size_t n = surfaces_.size();
    near_.assign(n * n, view_.count > f::kMostActive ? 1 : 0);
    if (view_.count <= f::kMostActive) {
      std::vector<std::uint32_t> all(n);
      for (std::uint32_t i = 0; i < n; ++i) all[i] = i;
      find_pairs(middle_, 0.5 * (box_.hi - box_.lo) + Vec3{1e-3, 1e-3, 1e-3}, all_, all);
    }
    for (std::size_t a = 0; a < n; ++a) {
      for (std::size_t b = a + 1; b < n; ++b) {
        if (near_[a * n + b] == 0) continue;
        if (!meet(surfaces_[a], surfaces_[b])) meet_somehow(surfaces_[a], surfaces_[b]);
        if (formula_.edges.size() > kMostEdges) return false;
      }
    }
    return true;
  }
```
<!-- context:end -->

## Connections
- [[dot-add()_11]] - `calls` [EXTRACTED]
- [[dot-clear_of()]] - `calls` [EXTRACTED]
- [[dot-corner()_1]] - `calls` [EXTRACTED]
- [[dot-find_pairs()]] - `calls` [EXTRACTED]
- [[dot-meet()]] - `calls` [EXTRACTED]
- [[dot-meet_somehow()]] - `calls` [EXTRACTED]
- [[Finder]] - `method` [EXTRACTED]
- [[norm()_2]] - `calls` [INFERRED]

#graphify/code #graphify/EXTRACTED #community/Community_28
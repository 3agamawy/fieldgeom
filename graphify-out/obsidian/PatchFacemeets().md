---
source_file: "src/brep/patch_trim.cpp"
type: "code"
community: "Community 116"
location: "L833"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_116
---

# PatchFace::meets()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::brep::PatchFace::meets` · in [[patch_trim.cpp]] · [src/brep/patch_trim.cpp:833](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/patch_trim.cpp:833)

```cpp
bool PatchFace::meets(double u0, double u1, double v0, double v1) const {
  if (sides_.empty()) {
    return false;
  }
  const double lo[2] = {u0, v0};
  const double hi[2] = {u1, v1};
  std::uint32_t stack[64];
  int depth = 0;
  stack[depth++] = 0;
  while (depth > 0) {
    const Node2& node = side_nodes_[stack[--depth]];
    bool apart = false;
    for (const int k : {0, 1}) {
      const double grow = node.band / scale_[k];
      apart = apart || node.lo[k] - grow > hi[k] || node.hi[k] + grow < lo[k];
    }
    if (apart) {
      continue;
    }
    if (node.child[0] != kNoIndex) {
      stack[depth++] = node.child[0];
      stack[depth++] = node.child[1];
      continue;
    }
    for (std::uint32_t i = 0; i < node.count; ++i) {
      const Side& e = sides_[side_order_[node.first + i]];
      double t0 = 0.0;
      double t1 = 1.0;
      for (const int k : {0, 1}) {
        const double grow = e.band / scale_[k];
        const double a = lo[k] - grow - e.a[k];
        const double b = hi[k] + grow - e.a[k];
        const double d = e.b[k] - e.a[k];
        if (d == 0.0) {
          if (a > 0.0 || b < 0.0) {
            t0 = 2.0;
          }
          continue;
        }
        t0 = std::max(t0, std::min(a / d, b / d));
        t1 = std::min(t1, std::max(a / d, b / d));
      }
      if (t0 <= t1 + 1e-12) {
        return true;
      }
    }
  }
  return false;
}
```
<!-- context:end -->

## Connections
- [[PatchFace]] - `method` [EXTRACTED]
- [[patch_trim.cpp]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_116
---
source_file: "src/brep/patch_trim.cpp"
type: "code"
community: "Community 116"
location: "L763"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_116
---

# PatchFace::inside()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::brep::PatchFace::inside` · in [[patch_trim.cpp]] · [src/brep/patch_trim.cpp:763](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/patch_trim.cpp:763)

```cpp
Tri PatchFace::inside(double u, double v) const {
  if (sides_.empty()) {
    return Tri::Yes;
  }
  const double p[2] = {scale_[0] * u, scale_[1] * v};
  const auto away = [&](const Node2& n) {
    double sum = 0.0;
    for (const int k : {0, 1}) {
      const double d = std::max({scale_[k] * n.lo[k] - p[k], p[k] - scale_[k] * n.hi[k], 0.0});
      sum += d * d;
    }
    return std::sqrt(sum);
  };
  double best = kInf;
  std::uint32_t which = kNoIndex;
  double part = 0.0;
  std::uint32_t stack[64];
  int depth = 0;
  stack[depth++] = 0;
  while (depth > 0) {
    const Node2& node = side_nodes_[stack[--depth]];
    if (away(node) > std::max(best, node.band)) {
      continue;
    }
    if (node.child[0] != kNoIndex) {
      const bool left = away(side_nodes_[node.child[0]]) <= away(side_nodes_[node.child[1]]);
      stack[depth++] = node.child[left ? 1 : 0];
      stack[depth++] = node.child[left ? 0 : 1];
      continue;
    }
    for (std::uint32_t i = 0; i < node.count; ++i) {
      const std::uint32_t index = side_order_[node.first + i];
      const Side& e = sides_[index];
      const double a[2] = {scale_[0] * e.a[0], scale_[1] * e.a[1]};
      const double d[2] = {scale_[0] * e.b[0] - a[0], scale_[1] * e.b[1] - a[1]};
      const double len2 = d[0] * d[0] + d[1] * d[1];
      const double along = (p[0] - a[0]) * d[0] + (p[1] - a[1]) * d[1];
      const double at = len2 > 0.0 ? std::clamp(along / len2, 0.0, 1.0) : 0.0;
      const double off = hypot2(p[0] - a[0] - at * d[0], p[1] - a[1] - at * d[1]);
      if (off <= e.band) {
        return Tri::Maybe;
      }
      if (off < best) {
        best = off;
        which = index;
        part = at;
      }
    }
  }
  if (which == kNoIndex) {
    return Tri::Maybe;  // not a place
  }
  const double here[2] = {u, v};
  const Side& e = sides_[which];
  const bool left = cross2(e.a, e.b, here) > 0.0;
  const std::uint32_t other = part <= 0.0 ? e.before : (part >= 1.0 ? e.after : kNoIndex);
  if (other == kNoIndex) {
    return left ? Tri::Yes : Tri::No;
  }
  // The nearest place is a corner. Where the boundary turns left there, the face is what lies to
  // the left of both sides. Where it turns right, what lies to the left of either.
  const Side& o = sides_[other];
  const bool also = cross2(o.a, o.b, here) > 0.0;
  const Side& in = part <= 0.0 ? o : e;
  const Side& out = part <= 0.0 ? e : o;
  const double turn =
      (in.b[0] - in.a[0]) * (out.b[1] - out.a[1]) - (in.b[1] - in.a[1]) * (out.b[0] - out.a[0]);
  return (turn > 0.0 ? left && also : left || also) ? Tri::Yes : Tri::No;
}
```
<!-- context:end -->

## Connections
- [[PatchFace]] - `method` [EXTRACTED]
- [[Tri]] - `references` [EXTRACTED]
- [[cross2()]] - `calls` [EXTRACTED]
- [[hypot2()]] - `calls` [INFERRED]
- [[patch_trim.cpp]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_116
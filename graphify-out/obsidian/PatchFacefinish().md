---
source_file: "src/brep/patch_trim.cpp"
type: "code"
community: "Community 155"
location: "L617"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_155
---

# PatchFace::finish()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::brep::PatchFace::finish` · in [[patch_trim.cpp]] · [src/brep/patch_trim.cpp:617](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/patch_trim.cpp:617)

```cpp
// Leaves out what is outside the face, and cuts off what the rest has beyond it.
void PatchFace::finish() {
  const auto size = static_cast<std::size_t>(surface_.size());
  // Beyond the sides, on each of their four sides, the surface is all inside the face or all
  // outside. What is outside is cut off, a little beyond the sides: so far that float32 can tell
  // the end from the sides (the bricks, patch_pieces.cpp).
  const double ends_lo[2] = {surface_.ku.front(), surface_.kv.front()};
  const double ends_hi[2] = {surface_.ku.back(), surface_.kv.back()};
  double lo[2] = {-kInf, -kInf};
  double hi[2] = {kInf, kInf};
  const double span = scale_[0] * (ends_hi[0] - ends_lo[0]) + scale_[1] * (ends_hi[1] - ends_lo[1]);
  for (int k = 0; k < 2 && !sides_.empty(); ++k) {
    const double more = (4.0 * side_nodes_[0].band + 2.5e-7 * span) / scale_[k];
    const double from = side_nodes_[0].lo[k] - more;
    const double to = side_nodes_[0].hi[k] + more;
    const double other = 0.5 * (ends_lo[1 - k] + ends_hi[1 - k]);
    const auto outside = [&](double at) {
      return inside(k == 0 ? at : other, k == 0 ? other : at) != Tri::Yes;
    };
    if (from > ends_lo[k] && outside(0.5 * (ends_lo[k] + from))) {
      lo[k] = from;
    }
    if (to < ends_hi[k] && outside(0.5 * (to + ends_hi[k]))) {
      hi[k] = to;
    }
  }
  std::vector<Leaf> kept;
  std::vector<Control> points;
  for (Leaf l : leaves_) {
    l.cut = meets(l.u0, l.u1, l.v0, l.v1);
    if (!l.cut && inside(0.5 * (l.u0 + l.u1), 0.5 * (l.v0 + l.v1)) != Tri::Yes) {
      continue;
    }
    Control* c = &points_[l.first];
    if (l.cut) {
      const double u = l.u1 - l.u0;
      const double v = l.v1 - l.v0;
      const double part[2][2] = {
          {std::clamp((lo[0] - l.u0) / u, 0.0, 1.0), std::clamp((hi[0] - l.u0) / u, 0.0, 1.0)},
          {std::clamp((lo[1] - l.v0) / v, 0.0, 1.0), std::clamp((hi[1] - l.v0) / v, 0.0, 1.0)}};
      for (const int k : {0, 1}) {
        if (part[k][1] - part[k][0] > 1e-9 && part[k][1] - part[k][0] < 1.0) {
          patch::keep(c, surface_.du, surface_.dv, k, part[k][0], part[k][1]);
          double& from = k == 0 ? l.u0 : l.v0;
          double& to = k == 0 ? l.u1 : l.v1;
          const double start = from;
          const double width = to - from;
          if (part[k][0] > 0.0) {
            from = start + part[k][0] * width;
          }
          if (part[k][1] < 1.0) {
            to = start + part[k][1] * width;
          }
        }
      }
    }
    const auto first = static_cast<std::uint32_t>(points.size());
    points.insert(points.end(), c, c + size);
    l.first = first;
    kept.push_back(l);
  }
  leaves_ = std::move(kept);
  points_ = std::move(points);
  nodes_.clear();
  if (!leaves_.empty()) {
    grow(0, static_cast<std::uint32_t>(leaves_.size()));
    box_ = nodes_[0].box;
  }
}
```
<!-- context:end -->

## Connections
- [[dot-grow()]] - `calls` [EXTRACTED]
- [[dot-inside()]] - `calls` [EXTRACTED]
- [[dot-meets()]] - `calls` [EXTRACTED]
- [[dot-size()_2]] - `calls` [INFERRED]
- [[PatchFace]] - `method` [EXTRACTED]
- [[patch_trim.cpp]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_155
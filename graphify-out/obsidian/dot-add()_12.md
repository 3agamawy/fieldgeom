---
source_file: "bench/freeform_trial.cpp"
type: "code"
community: "Community 210"
location: "L191"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_210
---

# .add()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::brep::PatchExport::add` · in [[freeform_trial.cpp]] · [bench/freeform_trial.cpp:191](vscode://file/C:/Users/3agamawy/fieldgeom/bench/freeform_trial.cpp:191)

```cpp
  static void add(const PatchFace& f, const Vec3& centre, trial::Part& out,
                  std::vector<Box>& boxes) {
    const PatchSurface& s = f.surface_;
    const auto first_node = static_cast<std::uint32_t>(out.side_nodes.size());
    const auto first_side = static_cast<std::uint32_t>(out.sides.size());
    const double mid[2] = {0.5 * (s.ku.front() + s.ku.back()), 0.5 * (s.kv.front() + s.kv.back())};
    const auto flat = [&](double x, int k) { return (x - mid[k]) * f.scale_[k]; };
    for (const PatchFace::Leaf& l : f.leaves_) {
      cut(f, l, {0.0, 1.0, 0.0, 1.0}, 0, l.cut, first_node, flat, centre, out, boxes);
    }
    // What float32 does to a place in the plane of the parameters, and to the place found.
    const double loss =
        1e-6 * (std::fabs(flat(s.ku.back(), 0)) + std::fabs(flat(s.kv.back(), 1))) + 2e-5;
    std::vector<std::uint32_t> now(f.sides_.size());
    for (std::size_t i = 0; i < f.side_order_.size(); ++i) {
      now[f.side_order_[i]] = first_side + static_cast<std::uint32_t>(i);
    }
    for (const std::uint32_t i : f.side_order_) {
      const PatchFace::Side& e = f.sides_[i];
      trial::Side to{};
      for (int k = 0; k < 2; ++k) {
        to.a[k] = static_cast<float>(flat(e.a[k], k));
        to.b[k] = static_cast<float>(flat(e.b[k], k));
      }
      to.band = up(e.band + loss);
      to.before = e.before == kNoIndex ? trial::kNone : now[e.before];
      to.after = e.after == kNoIndex ? trial::kNone : now[e.after];
      out.sides.push_back(to);
    }
    for (const PatchFace::Node2& n : f.side_nodes_) {
      trial::SideNode to{};
      for (int k = 0; k < 2; ++k) {
        to.lo[k] = down(flat(n.lo[k], k));
        to.hi[k] = up(flat(n.hi[k], k));
        to.child[k] = n.child[k] == kNoIndex ? trial::kNone : first_node + n.child[k];
      }
      to.band = up(n.band + loss);
      to.first = first_side + n.first;
      to.count = n.count;
      out.side_nodes.push_back(to);
    }
  }
```
<!-- context:end -->

## Connections
- [[dot-cut()]] - `calls` [EXTRACTED]
- [[dot-down()_1]] - `calls` [EXTRACTED]
- [[dot-part()]] - `calls` [EXTRACTED]
- [[dot-up()_1]] - `calls` [EXTRACTED]
- [[Box_2]] - `references` [EXTRACTED]
- [[Part_19]] - `references` [EXTRACTED]
- [[PatchExport_1]] - `method` [EXTRACTED]
- [[PatchFace]] - `references` [EXTRACTED]
- [[Vec3]] - `references` [EXTRACTED]
- [[vector_120]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_210
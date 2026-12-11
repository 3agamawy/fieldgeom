---
source_file: "src/brep/patch_pieces.cpp"
type: "code"
community: "Community 26"
location: "L484"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_26
---

# .trim()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::brep::PatchExport::trim` · in [[patch_pieces.cpp]] · [src/brep/patch_pieces.cpp:484](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/patch_pieces.cpp:484)

```cpp
  // The boundary, with its sides in the order in which the nodes list them.
  void trim() {
    const auto first = static_cast<std::uint32_t>(out_.sides.size());
    // What float32 does to a place in the plane of the parameters.
    const double loss =
        2.5e-7 * (std::fabs(flat(s_.ku.back(), 0)) + std::fabs(flat(s_.kv.back(), 1)));
    std::vector<std::uint32_t> now(f_.sides_.size());
    for (std::size_t i = 0; i < f_.side_order_.size(); ++i) {
      now[f_.side_order_[i]] = first + static_cast<std::uint32_t>(i);
    }
    for (const std::uint32_t i : f_.side_order_) {
      const PatchFace::Side& e = f_.sides_[i];
      brick::TrimSide to{};
      for (int k = 0; k < 2; ++k) {
        to.a[k] = static_cast<float>(flat(e.a[k], k));
        to.b[k] = static_cast<float>(flat(e.b[k], k));
      }
      to.band = up(e.band + loss);
      to.before = e.before == kNoIndex ? brick::kNoTrim : now[e.before];
      to.after = e.after == kNoIndex ? brick::kNoTrim : now[e.after];
      out_.sides.push_back(to);
    }
    for (const PatchFace::Node2& n : f_.side_nodes_) {
      brick::TrimNode to{};
      for (int k = 0; k < 2; ++k) {
        to.lo[k] = down(flat(n.lo[k], k));
        to.hi[k] = up(flat(n.hi[k], k));
        to.child[k] = n.child[k] == kNoIndex ? brick::kNoTrim : root_ + n.child[k];
      }
      to.band = up(n.band + loss);
      to.first = first + n.first;
      to.count = n.count;
      out_.nodes.push_back(to);
    }
  }
```
<!-- context:end -->

## Connections
- [[dot-down()_1]] - `calls` [EXTRACTED]
- [[dot-flat()]] - `calls` [EXTRACTED]
- [[dot-run()_12]] - `calls` [EXTRACTED]
- [[dot-up()_1]] - `calls` [EXTRACTED]
- [[PatchExport]] - `method` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_26
---
source_file: "src/brep/patch_pieces.cpp"
type: "code"
community: "Community 26"
location: "L274"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_26
---

# .find_poles()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::brep::PatchExport::find_poles` · in [[patch_pieces.cpp]] · [src/brep/patch_pieces.cpp:274](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/patch_pieces.cpp:274)

```cpp
  // Where a side of the surface runs together in one point, as at the poles of a sphere.
  void find_poles(const PatchFace::Leaf& l) {
    const int rows = s_.du + 1;
    const int columns = s_.dv + 1;
    const bool at_end[4] = {l.u0 <= s_.ku.front(), l.u1 >= s_.ku.back(), l.v0 <= s_.kv.front(),
                            l.v1 >= s_.kv.back()};
    for (int end = 0; end < 4; ++end) {
      if (!at_end[end]) {
        continue;
      }
      const int first = end == 1 ? (rows - 1) * columns : (end == 3 ? columns - 1 : 0);
      const int step = end < 2 ? 1 : columns;
      const Control* c = &f_.points_[l.first + static_cast<std::size_t>(first)];
      const Vec3 pole = patch::place(c[0]);
      bool together = true;
      for (int i = 1; i < (end < 2 ? columns : rows); ++i) {
        together = together && norm(patch::place(c[i * step]) - pole) <= 1e-6 * size_of_face_;
      }
      if (together && std::none_of(poles_.begin(), poles_.end(), [&](const Vec3& q) {
            return norm(q - pole) <= 1e-5 * size_of_face_;
          })) {
        poles_.push_back(pole);
      }
    }
  }
```
<!-- context:end -->

## Connections
- [[dot-run()_16]] - `calls` [EXTRACTED]
- [[Leaf_13]] - `references` [EXTRACTED]
- [[PatchExport]] - `method` [EXTRACTED]
- [[norm()_3]] - `calls` [INFERRED]

#graphify/code #graphify/EXTRACTED #community/Community_26
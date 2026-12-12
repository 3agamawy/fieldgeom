---
source_file: "src/brep/patch_pieces.cpp"
type: "code"
community: "Community 26"
location: "L76"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_26
---

# .run()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::brep::PatchExport::run` · in [[patch_pieces.cpp]] · [src/brep/patch_pieces.cpp:76](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/patch_pieces.cpp:76)

```cpp
  void run() {
    const Vec3 size = f_.box_.hi - f_.box_.lo;
    size_of_face_ = norm(size);
    // Few points have their nearest place on a face that is small against the solid, so more of
    // those may be left to the reference.
    uneven_ =
        std::clamp(kUneven * 0.05 * solid_ / std::max(size_of_face_, 1e-300), kUneven, kMostUneven);
    for (const PatchFace::Leaf& l : f_.leaves_) {
      find_poles(l);
    }
    // And a face gets about as many pieces as its share of the solid. One that wants more for its
    // second derivatives is cut again, less finely: a point near a piece whose second derivatives
    // change more is found by searching, or else left to the reference.
    const double share = size_of_face_ / std::max(solid_, size_of_face_);
    budget_ = std::max(kFewest,
                       static_cast<std::size_t>(static_cast<double>(kMostPieces) * share * share));
    for (;;) {
      over_ = false;
      for (const PatchFace::Leaf& l : f_.leaves_) {
        leaf_ = {l.u0, l.u1, l.v0, l.v1};
        const auto from = f_.points_.begin() + static_cast<std::ptrdiff_t>(l.first);
        cut(std::vector<Control>(from, from + static_cast<std::ptrdiff_t>(size_)), leaf_, 0, l.cut);
        if (over_) {
          break;
        }
      }
      if (!over_) {
        break;
      }
      uneven_ = uneven_ > kLooseUneven ? kInf : 4.0 * uneven_;
      if (uneven_ == kInf) {  // the last time: past kMostPieces nothing is cut any more
        budget_ = std::numeric_limits<std::size_t>::max();
      }
      out_.all.resize(first_);
      out_.rest.clear();
      boxes_.clear();
      errors_.clear();
      at_side_.clear();
      steepest_ = 0.0F;
    }
    for (const std::size_t i : at_side_) {
      out_.all[i].stretch = steepest_;
    }
    trim();
    std::vector<std::uint32_t> order(boxes_.size());
    std::iota(order.begin(), order.end(), 0U);
    if (!order.empty()) {
      const std::size_t parts = std::clamp<std::size_t>(order.size() / kInPart, 1, kMostParts);
      grow(order, std::max<std::size_t>(order.size() / parts, 1));
    }
  }
```
<!-- context:end -->

## Connections
- [[dot-cut()_2]] - `calls` [EXTRACTED]
- [[dot-find_poles()]] - `calls` [EXTRACTED]
- [[dot-grow()_4]] - `calls` [EXTRACTED]
- [[dot-trim()]] - `calls` [EXTRACTED]
- [[PatchExport]] - `method` [EXTRACTED]
- [[norm()_3]] - `calls` [INFERRED]

#graphify/code #graphify/EXTRACTED #community/Community_26
---
source_file: "src/brep/patch_pieces.cpp"
type: "code"
community: "Community 26"
location: "L444"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_26
---

# .grow()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::brep::PatchExport::grow` · in [[patch_pieces.cpp]] · [src/brep/patch_pieces.cpp:444](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/patch_pieces.cpp:444)

```cpp
  // The tree over some of the pieces. Every stretch of at most `part` pieces that is not inside
  // another one becomes a part of the face. 0: they are parts already.
  std::uint32_t grow(std::span<std::uint32_t> some, std::size_t part) {
    const Box3 all = around(some);
    const bool whole = part != 0 && some.size() <= part;
    std::uint32_t at = 0;
    if (some.size() == 1) {
      at = static_cast<std::uint32_t>(first_ + some[0]) | brick::kIsPiece;
    } else {
      const Vec3 size = all.hi - all.lo;
      const auto middle = [&](std::uint32_t i) {
        const Vec3 m = boxes_[i].lo + boxes_[i].hi;
        return size.x >= size.y && size.x >= size.z ? m.x : (size.y >= size.z ? m.y : m.z);
      };
      const std::size_t half = some.size() / 2;
      std::nth_element(some.begin(), some.begin() + static_cast<std::ptrdiff_t>(half), some.end(),
                       [&](std::uint32_t a, std::uint32_t b) { return middle(a) < middle(b); });
      at = static_cast<std::uint32_t>(out_.tree.size());
      out_.tree.emplace_back();
      const std::span<std::uint32_t> sides[2] = {some.first(half), some.subspan(half)};
      for (int k = 0; k < 2; ++k) {
        const Box3 box = around(sides[k]);
        const std::uint32_t child = grow(sides[k], whole ? 0 : part);
        brick::PieceNode& node = out_.tree[at];
        const Vec3 lo = box.lo - mid_;
        const Vec3 hi = box.hi - mid_;
        node.lo[k] = {down(lo.x), down(lo.y), down(lo.z)};
        node.hi[k] = {up(hi.x), up(hi.y), up(hi.z)};
        node.child[k] = child;
      }
    }
    if (whole) {
      double error = 0.0;
      for (const std::uint32_t i : some) {
        error = std::max(error, errors_[i]);
      }
      out_.parts.push_back({at, error, all});
    }
    return at;
  }
```
<!-- context:end -->

## Connections
- [[dot-around()_2]] - `calls` [EXTRACTED]
- [[dot-down()_1]] - `calls` [EXTRACTED]
- [[dot-grow()_4]] - `calls` [EXTRACTED]
- [[dot-run()_12]] - `calls` [EXTRACTED]
- [[dot-up()_1]] - `calls` [EXTRACTED]
- [[PatchExport]] - `method` [EXTRACTED]
- [[size_t_32]] - `references` [EXTRACTED]
- [[span_19]] - `references` [EXTRACTED]
- [[uint32_t_50]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_26
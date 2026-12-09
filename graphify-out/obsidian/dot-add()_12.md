---
source_file: "src/brep/patch_trim.cpp"
type: "code"
community: "Community 155"
location: "L353"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_155
---

# .add()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::brep::PatchTracer::add` · in [[patch_trim.cpp]] · [src/brep/patch_trim.cpp:353](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/patch_trim.cpp:353)

```cpp
  // Turns the samples of a piece into straight sides, as few as stay within kStray of them.
  void add(std::vector<Sample>& piece) {
    if (sense_ < 0.0) {
      std::reverse(piece.begin(), piece.end());
      for (std::size_t k = 0; k + 1 < piece.size(); ++k) {
        piece[k].off = piece[k + 1].off;
      }
    }
    to_its_side(piece);
    const auto first = static_cast<std::uint32_t>(f_.sides_.size());
    simplify(piece, 0, piece.size() - 1);
    const auto last = static_cast<std::uint32_t>(f_.sides_.size());
    for (std::uint32_t i = first; i + 1 < last; ++i) {
      f_.sides_[i].after = i + 1;
      f_.sides_[i + 1].before = i;
    }
  }
```
<!-- context:end -->

## Connections
- [[dot-run()_14]] - `calls` [EXTRACTED]
- [[dot-simplify()]] - `calls` [EXTRACTED]
- [[dot-to_its_side()]] - `calls` [EXTRACTED]
- [[PatchTracer]] - `method` [EXTRACTED]
- [[Sample_2]] - `references` [EXTRACTED]
- [[vector_32]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_155
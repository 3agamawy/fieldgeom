---
source_file: "src/brep/patch_pieces.cpp"
type: "code"
community: "Community 259"
location: "L436"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_259
---

# .around()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::brep::PatchExport::around` · in [[patch_pieces.cpp]] · [src/brep/patch_pieces.cpp:436](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/patch_pieces.cpp:436)

```cpp
  Box3 around(std::span<const std::uint32_t> some) const {
    Box3 o = boxes_[some[0]];
    for (const std::uint32_t i : some) {
      const Box3& b = boxes_[i];
      o.lo = {std::min(o.lo.x, b.lo.x), std::min(o.lo.y, b.lo.y), std::min(o.lo.z, b.lo.z)};
      o.hi = {std::max(o.hi.x, b.hi.x), std::max(o.hi.y, b.hi.y), std::max(o.hi.z, b.hi.z)};
    }
    return o;
  }
```
<!-- context:end -->

## Connections
- [[dot-grow()_4]] - `calls` [EXTRACTED]
- [[Box3]] - `references` [EXTRACTED]
- [[PatchExport]] - `method` [EXTRACTED]
- [[span_19]] - `references` [EXTRACTED]
- [[uint32_t_51]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_259
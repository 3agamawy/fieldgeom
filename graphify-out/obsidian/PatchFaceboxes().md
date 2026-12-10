---
source_file: "src/brep/patch_trim.cpp"
type: "code"
community: "Community 155"
location: "L883"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_155
---

# PatchFace::boxes()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::brep::PatchFace::boxes` · in [[patch_trim.cpp]] · [src/brep/patch_trim.cpp:883](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/patch_trim.cpp:883)

```cpp
std::vector<Box3> PatchFace::boxes(std::size_t most) const {
  std::vector<std::uint32_t> now;
  if (!nodes_.empty()) {
    now.push_back(0);
  }
  for (bool more = true; more;) {
    more = false;
    std::vector<std::uint32_t> next;
    for (const std::uint32_t i : now) {
      if (nodes_[i].child[0] == kNoIndex) {
        next.push_back(i);
      } else {
        next.push_back(nodes_[i].child[0]);
        next.push_back(nodes_[i].child[1]);
        more = true;
      }
    }
    if (next.size() > most) {
      break;
    }
    now = std::move(next);
  }
  std::vector<Box3> out;
  for (const std::uint32_t i : now) {
    out.push_back(nodes_[i].box);
  }
  return out;
}
```
<!-- context:end -->

## Connections
- [[Box3]] - `references` [EXTRACTED]
- [[PatchFace]] - `method` [EXTRACTED]
- [[patch_trim.cpp]] - `contains` [EXTRACTED]
- [[size_t_11]] - `references` [EXTRACTED]
- [[vector_32]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_155
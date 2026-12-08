---
source_file: "src/brep/patch_ray.cpp"
type: "code"
community: "Community 158"
location: "L51"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_158
---

# .run()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::brep::PatchRay::run` · in [[patch_ray.cpp]] · [src/brep/patch_ray.cpp:51](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/patch_ray.cpp:51)

```cpp
  bool run(std::vector<PatchCrossing>& out) {
    out.clear();
    std::uint32_t stack[64];
    int depth = 0;
    if (!f_.nodes_.empty()) {
      stack[depth++] = 0;
    }
    while (depth > 0) {
      const PatchFace::Node& node = f_.nodes_[stack[--depth]];
      if (!ray_may_meet(node.box, p_, way_, margin_)) {
        continue;
      }
      if (node.child[0] == kNoIndex) {
        for (std::uint32_t i = 0; i < node.count; ++i) {
          const PatchFace::Leaf& l = f_.leaves_[node.first + i];
          if (ray_may_meet(l.box, p_, way_, margin_) && !leaf(l, out)) {
            return false;
          }
        }
        continue;
      }
      stack[depth++] = node.child[1];
      stack[depth++] = node.child[0];
    }
    return true;
  }
```
<!-- context:end -->

## Connections
- [[dot-leaf()_3]] - `calls` [EXTRACTED]
- [[PatchCrossing]] - `references` [EXTRACTED]
- [[PatchRay]] - `method` [EXTRACTED]
- [[ray_may_meet()]] - `calls` [INFERRED]
- [[vector_27]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_158
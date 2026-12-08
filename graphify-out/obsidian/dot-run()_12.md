---
source_file: "src/brep/patch.cpp"
type: "code"
community: "Community 153"
location: "L636"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_153
---

# .run()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::brep::PatchSolver::run` · in [[patch.cpp]] · [src/brep/patch.cpp:636](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/patch.cpp:636)

```cpp
  PatchFoot run() {
    found().clear();
    if (f_.nodes_.empty()) {
      return {};
    }
    std::uint32_t stack[64];
    int depth = 0;
    stack[depth++] = 0;
    while (depth > 0) {
      const PatchFace::Node& node = f_.nodes_[stack[--depth]];
      if (away(node.box) > best_) {
        continue;
      }
      if (node.child[0] == kNoIndex) {
        for (std::uint32_t i = 0; i < node.count; ++i) {
          leaf(f_.leaves_[node.first + i]);
        }
        continue;
      }
      const bool left = away(f_.nodes_[node.child[0]].box) <= away(f_.nodes_[node.child[1]].box);
      stack[depth++] = node.child[left ? 1 : 0];
      stack[depth++] = node.child[left ? 0 : 1];
    }
    return answer();
  }
```
<!-- context:end -->

## Connections
- [[dot-answer()]] - `calls` [EXTRACTED]
- [[dot-away()]] - `calls` [EXTRACTED]
- [[dot-found()]] - `calls` [INFERRED]
- [[dot-leaf()_4]] - `calls` [EXTRACTED]
- [[PatchFoot]] - `references` [EXTRACTED]
- [[PatchSolver]] - `method` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_153
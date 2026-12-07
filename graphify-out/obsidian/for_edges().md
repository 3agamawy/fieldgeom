---
source_file: "src/brep/face_set_data.h"
type: "code"
community: "Community 25"
location: "L114"
tags:
  - graphify/code
  - graphify/INFERRED
  - community/Community_25
---

# for_edges()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[face_set_data.h]] · [src/brep/face_set_data.h:114](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/face_set_data.h:114)

```cpp
// Calls `visit` with the position in f.trim of every edge that `skip` does not rule out by its
// box. `skip` is asked about the boxes of the hierarchy and then about each edge's own box, so
// the edges visited are the same with and without a hierarchy as long as a box that is skipped
// holds no box that is not. `visit` returns false to stop, and then so does this.
template <class Skip, class Visit>
bool for_edges(const std::vector<PEdge>& edges, const PFace& f, const Skip& skip,
               const Visit& visit) {
  const auto one = [&](std::uint32_t i) { return skip(edges[f.trim[i].edge].box) || visit(i); };
  if (f.nodes.empty()) {
    for (std::uint32_t i = 0; i < f.trim.size(); ++i) {
      if (!one(i)) {
        return false;
      }
    }
    return true;
  }
  std::uint32_t stack[64];  // the hierarchy halves its items at every level: 32 levels at most
  int depth = 0;
  stack[depth++] = 0;
  while (depth > 0) {
    const Node& node = f.nodes[stack[--depth]];
    if (skip(node.box)) {
      continue;
    }
    if (node.child[0] != kNoIndex) {
      stack[depth++] = node.child[1];
      stack[depth++] = node.child[0];
      continue;
    }
    for (std::uint32_t i = 0; i < node.count; ++i) {
      if (!one(f.order[node.first + i])) {
        return false;
      }
    }
  }
  return true;
}
```
<!-- context:end -->

## Connections
- [[dot-boundary()]] - `calls` [INFERRED]
- [[dot-narrow()]] - `calls` [INFERRED]
- [[PEdge]] - `references` [EXTRACTED]
- [[PFace]] - `references` [EXTRACTED]
- [[by_rays()]] - `calls` [INFERRED]
- [[face_set_data.h]] - `contains` [EXTRACTED]
- [[finish_hit()]] - `calls` [INFERRED]
- [[odd()]] - `calls` [INFERRED]
- [[vector_44]] - `references` [EXTRACTED]

#graphify/code #graphify/INFERRED #community/Community_25
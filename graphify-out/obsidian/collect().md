---
source_file: "tests/scene_support.h"
type: "code"
community: "View Page Builder"
location: "L104"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/View_Page_Builder
---

# collect()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[scene_support.h]] · [tests/scene_support.h:104](vscode://file/C:/Users/3agamawy/fieldgeom/tests/scene_support.h:104)

```cpp
inline void collect(const Graph& g, NodeId id, const Frame3& frame, double scale,
                    std::vector<Placed>& out) {
  const Node& n = *g.find(id);
  if (is_primitive(n.kind)) {
    out.push_back({static_cast<Shape>(n.kind), kernel_sizes(g, n), frame, scale, id});
    return;
  }
  for (const NodeId child : g.active_inputs(n)) {
    if (n.kind == Kind::Transform) {
      const Frame3 t = frame_of(g, n);
      const Frame3 inner{to_world(frame, scale * t.origin), rotate(frame, t.x), rotate(frame, t.y),
                         rotate(frame, t.z)};
      collect(g, child, inner, scale, out);
    } else if (n.kind == Kind::Scale) {
      collect(g, child, frame, scale * g.value(n.args[0]), out);
    } else {
      collect(g, child, frame, scale, out);
    }
  }
}
```
<!-- context:end -->

## Connections
- [[Frame3]] - `references` [EXTRACTED]
- [[Graph]] - `references` [EXTRACTED]
- [[NodeId]] - `references` [EXTRACTED]
- [[Placed_1]] - `references` [EXTRACTED]
- [[collect()]] - `calls` [EXTRACTED]
- [[frame_of()]] - `calls` [EXTRACTED]
- [[is_primitive()]] - `calls` [EXTRACTED]
- [[kernel_sizes()]] - `calls` [EXTRACTED]
- [[placed_primitives()]] - `calls` [EXTRACTED]
- [[rotate()_1]] - `calls` [INFERRED]
- [[scene_support.h]] - `contains` [EXTRACTED]
- [[to_world()_1]] - `calls` [INFERRED]
- [[vector_36]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/View_Page_Builder
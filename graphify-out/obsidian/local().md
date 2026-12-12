---
source_file: "src/feature/edit.cpp"
type: "code"
community: "Community 172"
location: "L135"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_172
---

# local()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[edit.cpp]] · [src/feature/edit.cpp:135](vscode://file/C:/Users/3agamawy/fieldgeom/src/feature/edit.cpp:135)

```cpp
Local local(const graph::Shape& shape, NodeId root, const compile::Resources& resources) {
  Local out;
  out.program = compile::compile(shape.graph, root, resources).program;
  if (out.program != nullptr) {
    const Box3& b = out.program->bounds;
    const double size = norm(b.hi - b.lo);
    out.on = 1e-9 * (1.0 + (std::isfinite(size) ? size : 1.0));
  }
  return out;
}
```
<!-- context:end -->

## Connections
- [[Local]] - `references` [EXTRACTED]
- [[NodeId]] - `references` [EXTRACTED]
- [[Resources]] - `references` [EXTRACTED]
- [[Shape_7]] - `references` [EXTRACTED]
- [[edit.cpp]] - `contains` [EXTRACTED]
- [[norm()_3]] - `calls` [INFERRED]
- [[status()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_172
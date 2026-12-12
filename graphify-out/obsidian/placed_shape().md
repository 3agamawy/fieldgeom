---
source_file: "tests/far_from_origin_test.cpp"
type: "code"
community: "Community 67"
location: "L110"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_67
---

# placed_shape()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[far_from_origin_test.cpp]] · [tests/far_from_origin_test.cpp:110](vscode://file/C:/Users/3agamawy/fieldgeom/tests/far_from_origin_test.cpp:110)

```cpp
// A design under one Transform, as a shape file says it.
std::string placed_shape(const std::string& text) {
  fg::graph::Shape shape;
  fg::Diagnostics found;
  if (!fg::graph::from_json(text, shape, found)) return {};
  shape.root = shape.graph.add(fg::graph::Kind::Transform, {shape.root}, {kFar, kFar, kFar});
  return fg::graph::to_json(shape);
}
```
<!-- context:end -->

## Connections
- [[Graph]] - `references` [INFERRED]
- [[TEST()_45]] - `calls` [EXTRACTED]
- [[far_from_origin_test.cpp]] - `contains` [EXTRACTED]
- [[string_128]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_67
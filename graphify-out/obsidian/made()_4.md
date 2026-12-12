---
source_file: "tests/view_test.cpp"
type: "code"
community: "Community 397"
location: "L38"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_397
---

# made()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[view_test.cpp]] · [tests/view_test.cpp:38](vscode://file/C:/Users/3agamawy/fieldgeom/tests/view_test.cpp:38)

```cpp
Part made(std::string name, const Graph& g, NodeId root) {
  Part p;
  p.name = std::move(name);
  fg::compile::Compiled c = fg::compile::compile(g, root);
  EXPECT_NE(c.program, nullptr) << p.name;
  p.program = c.program;
  if (p.program != nullptr) p.evaluator = fg::eval::make_reference_evaluator(p.program);
  return p;
}
```
<!-- context:end -->

## Connections
- [[Graph]] - `references` [EXTRACTED]
- [[NodeId]] - `references` [EXTRACTED]
- [[Part_7]] - `references` [EXTRACTED]
- [[TEST()_35]] - `calls` [EXTRACTED]
- [[block()]] - `calls` [EXTRACTED]
- [[plate()]] - `calls` [EXTRACTED]
- [[ring()_1]] - `calls` [EXTRACTED]
- [[string_105]] - `references` [EXTRACTED]
- [[view_test.cpp]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_397
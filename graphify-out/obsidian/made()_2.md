---
source_file: "tests/export_test.cpp"
type: "code"
community: "Community 35"
location: "L41"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_35
---

# made()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[export_test.cpp]] · [tests/export_test.cpp:41](vscode://file/C:/Users/3agamawy/fieldgeom/tests/export_test.cpp:41)

```cpp
Part made(const Graph& g, NodeId root) {
  Part p;
  const fg::compile::Compiled c = fg::compile::compile(g, root);
  EXPECT_NE(c.program, nullptr);
  p.program = c.program;
  if (p.program != nullptr) p.evaluator = fg::eval::make_reference_evaluator(p.program);
  return p;
}
```
<!-- context:end -->

## Connections
- [[Graph]] - `references` [EXTRACTED]
- [[NodeId]] - `references` [EXTRACTED]
- [[Part_6]] - `references` [EXTRACTED]
- [[TEST()_22]] - `calls` [EXTRACTED]
- [[export_test.cpp]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_35
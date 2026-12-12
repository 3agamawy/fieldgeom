---
source_file: "tests/dfm_test.cpp"
type: "code"
community: "Community 332"
location: "L50"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_332
---

# made()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[dfm_test.cpp]] · [tests/dfm_test.cpp:50](vscode://file/C:/Users/3agamawy/fieldgeom/tests/dfm_test.cpp:50)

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
- [[Part_4]] - `references` [EXTRACTED]
- [[TEST()_27]] - `calls` [EXTRACTED]
- [[box_at()]] - `calls` [EXTRACTED]
- [[dfm_test.cpp]] - `contains` [EXTRACTED]
- [[tray()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_332
---
source_file: "tests/scan_test.cpp"
type: "code"
community: "Community 366"
location: "L32"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_366
---

# made()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[scan_test.cpp]] · [tests/scan_test.cpp:32](vscode://file/C:/Users/3agamawy/fieldgeom/tests/scan_test.cpp:32)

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
- [[Part_5]] - `references` [EXTRACTED]
- [[TEST()_32]] - `calls` [EXTRACTED]
- [[scan_test.cpp]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_366
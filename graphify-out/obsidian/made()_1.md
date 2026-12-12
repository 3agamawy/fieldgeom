---
source_file: "tests/curvature_test.cpp"
type: "code"
community: "Community 35"
location: "L32"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_35
---

# made()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[curvature_test.cpp]] · [tests/curvature_test.cpp:32](vscode://file/C:/Users/3agamawy/fieldgeom/tests/curvature_test.cpp:32)

```cpp
std::shared_ptr<const fg::compile::Program> made(const Graph& g, NodeId root) {
  const fg::compile::Compiled c = fg::compile::compile(g, root);
  EXPECT_NE(c.program, nullptr);
  return c.program;
}
```
<!-- context:end -->

## Connections
- [[Graph]] - `references` [EXTRACTED]
- [[NodeId]] - `references` [EXTRACTED]
- [[Program]] - `references` [EXTRACTED]
- [[TEST()_16]] - `calls` [EXTRACTED]
- [[curvature_test.cpp]] - `contains` [EXTRACTED]
- [[shared_ptr_35]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_35
---
source_file: "tests/feature_test.cpp"
type: "code"
community: "Surface and Curve Kinds"
location: "L94"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Surface_and_Curve_Kinds
---

# compiled()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[feature_test.cpp]] · [tests/feature_test.cpp:94](vscode://file/C:/Users/3agamawy/fieldgeom/tests/feature_test.cpp:94)

```cpp
std::shared_ptr<const fg::compile::Program> compiled(const Shape& s) {
  const fg::compile::Compiled c = fg::compile::compile(s.graph, s.root);
  EXPECT_NE(c.program, nullptr) << (c.diagnostics.empty() ? "" : c.diagnostics[0].message);
  return c.program;
}
```
<!-- context:end -->

## Connections
- [[Program]] - `references` [EXTRACTED]
- [[Shape_13]] - `references` [EXTRACTED]
- [[TEST()_14]] - `calls` [EXTRACTED]
- [[feature_test.cpp]] - `contains` [EXTRACTED]
- [[shared_ptr_9]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Surface_and_Curve_Kinds
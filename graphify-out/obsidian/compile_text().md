---
source_file: "tests/patch_id_test.cpp"
type: "code"
community: "Community 230"
location: "L223"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_230
---

# compile_text()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[patch_id_test.cpp]] · [tests/patch_id_test.cpp:223](vscode://file/C:/Users/3agamawy/fieldgeom/tests/patch_id_test.cpp:223)

```cpp
std::vector<fg::Diagnostic> compile_text(const std::string& text) {
  fg::graph::Shape shape;
  fg::Diagnostics found;
  EXPECT_TRUE(fg::graph::from_json(text, shape, found)) << text;
  return fg::compile::compile(shape.graph, shape.root).diagnostics;
}
```
<!-- context:end -->

## Connections
- [[Diagnostic]] - `references` [EXTRACTED]
- [[TEST()_17]] - `calls` [EXTRACTED]
- [[patch_id_test.cpp]] - `contains` [EXTRACTED]
- [[string_60]] - `references` [EXTRACTED]
- [[vector_64]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_230
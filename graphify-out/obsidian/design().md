---
source_file: "tests/boundary_test.cpp"
type: "code"
community: "Community 357"
location: "L38"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_357
---

# design()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[boundary_test.cpp]] · [tests/boundary_test.cpp:38](vscode://file/C:/Users/3agamawy/fieldgeom/tests/boundary_test.cpp:38)

```cpp
std::shared_ptr<const fg::compile::Program> design(const std::string& name) {
  std::ifstream in(std::string(FG_TEST_DATA_DIR) + "/" + name + ".shape.json", std::ios::binary);
  const std::string text((std::istreambuf_iterator<char>(in)), std::istreambuf_iterator<char>());
  fg::graph::Shape shape;
  fg::Diagnostics diagnostics;
  EXPECT_TRUE(fg::graph::from_json(text, shape, diagnostics)) << name;
  return fg::compile::compile(shape.graph, shape.root).program;
}
```
<!-- context:end -->

## Connections
- [[Program]] - `references` [EXTRACTED]
- [[TEST()_10]] - `calls` [EXTRACTED]
- [[boundary_test.cpp]] - `contains` [EXTRACTED]
- [[shared_ptr_28]] - `references` [EXTRACTED]
- [[string_80]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_357
---
source_file: "tests/shape_fingerprint_test.cpp"
type: "code"
community: "Community 254"
location: "L41"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_254
---

# part_of()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[shape_fingerprint_test.cpp]] · [tests/shape_fingerprint_test.cpp:41](vscode://file/C:/Users/3agamawy/fieldgeom/tests/shape_fingerprint_test.cpp:41)

```cpp
Part part_of(const std::string& name) {
  std::ifstream in(std::string(FG_TEST_DATA_DIR) + "/shape/" + name + ".shape.json",
                   std::ios::binary);
  std::ostringstream all;
  all << in.rdbuf();
  fg::graph::Shape shape;
  fg::Diagnostics found;
  EXPECT_TRUE(fg::graph::from_json(all.str(), shape, found)) << name;
  return {shape.graph, shape.root};
}
```
<!-- context:end -->

## Connections
- [[Part_4]] - `references` [EXTRACTED]
- [[TEST()_21]] - `calls` [EXTRACTED]
- [[parts()]] - `calls` [EXTRACTED]
- [[shape_fingerprint_test.cpp]] - `contains` [EXTRACTED]
- [[string_69]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_254
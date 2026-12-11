---
source_file: "tests/field_apart_test.cpp"
type: "code"
community: "Community 105"
location: "L50"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_105
---

# read()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[field_apart_test.cpp]] · [tests/field_apart_test.cpp:50](vscode://file/C:/Users/3agamawy/fieldgeom/tests/field_apart_test.cpp:50)

```cpp
Design read(const std::string& name) {
  std::ifstream in(std::string(FG_TEST_DATA_DIR) + "/shape/" + name + ".shape.json",
                   std::ios::binary);
  const std::string text(std::istreambuf_iterator<char>(in), {});
  fg::graph::Shape shape;
  fg::Diagnostics found;
  EXPECT_TRUE(fg::graph::from_json(text, shape, found)) << name;
  Design d{shape.graph, shape.root, {}};
  for (const Node& n : d.g.nodes()) d.was[n.id.v] = n.id.v;
  return d;
}
```
<!-- context:end -->

## Connections
- [[Design]] - `references` [EXTRACTED]
- [[TEST()_1]] - `calls` [EXTRACTED]
- [[field_apart_test.cpp]] - `contains` [EXTRACTED]
- [[string_3]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_105
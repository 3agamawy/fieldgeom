---
source_file: "tests/graph_test.cpp"
type: "code"
community: "Community 219"
location: "L39"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_219
---

# codes()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[graph_test.cpp]] · [tests/graph_test.cpp:39](vscode://file/C:/Users/3agamawy/fieldgeom/tests/graph_test.cpp:39)

```cpp
std::vector<std::string> codes(const Graph& g, NodeId root) {
  std::vector<std::string> out;
  for (const fg::Diagnostic& d : g.validate(root)) {
    EXPECT_EQ(d.severity, fg::Severity::Error);
    EXPECT_FALSE(d.message.empty());
    EXPECT_FALSE(d.effect.empty());
    out.push_back(d.code);
  }
  return out;
}
```
<!-- context:end -->

## Connections
- [[Graph]] - `references` [EXTRACTED]
- [[NodeId]] - `references` [EXTRACTED]
- [[TEST()_10]] - `calls` [EXTRACTED]
- [[graph_test.cpp]] - `contains` [EXTRACTED]
- [[string_45]] - `references` [EXTRACTED]
- [[vector_57]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_219
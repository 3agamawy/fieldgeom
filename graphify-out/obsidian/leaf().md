---
source_file: "tests/seam_free_test.cpp"
type: "code"
community: "Community 375"
location: "L95"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_375
---

# leaf()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[seam_free_test.cpp]] · [tests/seam_free_test.cpp:95](vscode://file/C:/Users/3agamawy/fieldgeom/tests/seam_free_test.cpp:95)

```cpp
NodeId leaf(Graph& g, Kind kind, const std::vector<double>& sizes, std::string_view name = {}) {
  const std::vector<Scalar> args(sizes.begin(), sizes.end());
  return g.add(kind, std::span<const NodeId>{}, std::span<const Scalar>(args), name);
}
```
<!-- context:end -->

## Connections
- [[Graph]] - `references` [EXTRACTED]
- [[Kind_31]] - `references` [EXTRACTED]
- [[NodeId]] - `references` [EXTRACTED]
- [[TEST()_27]] - `calls` [EXTRACTED]
- [[design()_1]] - `calls` [EXTRACTED]
- [[seam_free_test.cpp]] - `contains` [EXTRACTED]
- [[vector_118]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_375
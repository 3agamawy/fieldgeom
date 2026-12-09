---
source_file: "apps/fg/features.cpp"
type: "code"
community: "Community 53"
location: "L98"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_53
---

# Report

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[features.cpp]] · [apps/fg/features.cpp:98](vscode://file/C:/Users/3agamawy/fieldgeom/apps/fg/features.cpp:98)

```cpp
struct Report {
  const api::Scene& scene;
  const graph::Shape& shape;
  const std::vector<std::string>& edits;
  std::vector<feature::Status> states;
  bool counted = false;  // the surfaces: only a shape with a field has any to count
  feature::Coverage coverage;
  graph::ReferenceCount references;
};
```
<!-- context:end -->

## Connections
- [[Coverage]] - `references` [EXTRACTED]
- [[ReferenceCount]] - `references` [EXTRACTED]
- [[Scene_24]] - `references` [EXTRACTED]
- [[Shape_23]] - `references` [EXTRACTED]
- [[Status_11]] - `references` [EXTRACTED]
- [[TEST()_34]] - `references` [EXTRACTED]
- [[counted]] - `defines` [EXTRACTED]
- [[coverage_1]] - `defines` [EXTRACTED]
- [[features.cpp]] - `contains` [EXTRACTED]
- [[references]] - `defines` [EXTRACTED]
- [[states]] - `defines` [EXTRACTED]
- [[string_91]] - `references` [EXTRACTED]
- [[vector_100]] - `references` [EXTRACTED]
- [[write_json()]] - `references` [EXTRACTED]
- [[write_text()_1]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_53
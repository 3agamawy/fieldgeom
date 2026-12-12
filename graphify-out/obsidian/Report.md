---
source_file: "apps/fg/features.cpp"
type: "code"
community: "Community 53"
location: "L102"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_53
---

# Report

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[features.cpp]] · [apps/fg/features.cpp:102](vscode://file/C:/Users/3agamawy/fieldgeom/apps/fg/features.cpp:102)

```cpp
struct Report {
  const api::Scene& scene;
  const graph::Shape& shape;
  const std::vector<std::string>& edits;
  std::vector<feature::Status> states;
  bool counted = false;  // the surfaces: only a shape with a field has any to count
  feature::Coverage coverage;
  graph::ReferenceCount references;
  // An import with a field: its round features (fieldgeom/feature/recognise.h). Null otherwise.
  std::shared_ptr<api::Document> document;
};
```
<!-- context:end -->

## Connections
- [[Coverage_4]] - `references` [EXTRACTED]
- [[Document]] - `references` [EXTRACTED]
- [[ReferenceCount]] - `references` [EXTRACTED]
- [[Scene_34]] - `references` [EXTRACTED]
- [[Shape_26]] - `references` [EXTRACTED]
- [[Status_17]] - `references` [EXTRACTED]
- [[TEST()_1]] - `references` [EXTRACTED]
- [[counted]] - `defines` [EXTRACTED]
- [[coverage_5]] - `defines` [EXTRACTED]
- [[document_2]] - `defines` [EXTRACTED]
- [[features.cpp]] - `contains` [EXTRACTED]
- [[references_1]] - `defines` [EXTRACTED]
- [[report_of()]] - `references` [EXTRACTED]
- [[shared_ptr_48]] - `references` [EXTRACTED]
- [[states]] - `defines` [EXTRACTED]
- [[string_119]] - `references` [EXTRACTED]
- [[vector_133]] - `references` [EXTRACTED]
- [[write_json()_3]] - `references` [EXTRACTED]
- [[write_text()_2]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_53
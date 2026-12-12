---
source_file: "apps/fg/features.cpp"
type: "code"
community: "Community 53"
location: "L314"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_53
---

# report_of()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[features.cpp]] · [apps/fg/features.cpp:314](vscode://file/C:/Users/3agamawy/fieldgeom/apps/fg/features.cpp:314)

```cpp
// What both forms of the answer are written from. `document`: the open model with its edits,
// when the caller has one. Null: an import with a field gets one of its own, as it was read.
Report report_of(const std::shared_ptr<const api::Scene>& held, const graph::Shape& shape,
                 const std::vector<std::string>& edits,
                 const std::shared_ptr<api::Document>& document) {
  const api::Scene& scene = *held;
  Report report{scene,
                shape,
                edits,
                feature::check(shape, scene.program.get()),
                false,
                {},
                graph::count_references(shape.features, shape.graph),
                document};
  if (scene.program != nullptr && scene.faces == nullptr && !scene.solids.empty() &&
      report.document == nullptr) {
    report.document = api::Document::open(held);
  }
  if (scene.program != nullptr) {
    report.counted = true;
    report.coverage = feature::coverage(shape, *scene.program);
  }
  return report;
}
```
<!-- context:end -->

## Connections
- [[Document]] - `references` [EXTRACTED]
- [[Report]] - `references` [EXTRACTED]
- [[Scene_34]] - `references` [EXTRACTED]
- [[Shape_26]] - `references` [EXTRACTED]
- [[coverage_5]] - `calls` [EXTRACTED]
- [[features()]] - `calls` [EXTRACTED]
- [[features.cpp]] - `contains` [EXTRACTED]
- [[features_json()]] - `calls` [EXTRACTED]
- [[shared_ptr_48]] - `references` [EXTRACTED]
- [[string_119]] - `references` [EXTRACTED]
- [[vector_133]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_53
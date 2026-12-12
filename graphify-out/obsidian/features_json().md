---
source_file: "apps/fg/features.cpp"
type: "code"
community: "Community 53"
location: "L339"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_53
---

# features_json()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[features.cpp]] · [apps/fg/features.cpp:339](vscode://file/C:/Users/3agamawy/fieldgeom/apps/fg/features.cpp:339)

```cpp
void features_json(const std::shared_ptr<const api::Scene>& scene,
                   const std::shared_ptr<api::Document>& document, std::string& out) {
  const graph::Shape shape{scene->graph, scene->root, scene->features};
  const std::vector<std::string> no_edits;
  write_json(report_of(scene, shape, no_edits, document), out);
}
```
<!-- context:end -->

## Connections
- [[Document]] - `references` [EXTRACTED]
- [[Scene_34]] - `references` [EXTRACTED]
- [[features.cpp]] - `contains` [EXTRACTED]
- [[report_of()]] - `calls` [EXTRACTED]
- [[shared_ptr_48]] - `references` [EXTRACTED]
- [[string_119]] - `references` [EXTRACTED]
- [[write_json()_3]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_53
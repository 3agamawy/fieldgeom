---
source_file: "apps/fg/features.cpp"
type: "code"
community: "Community 53"
location: "L48"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_53
---

# feature_text()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[features.cpp]] · [apps/fg/features.cpp:48](vscode://file/C:/Users/3agamawy/fieldgeom/apps/fg/features.cpp:48)

```cpp
std::string feature_text(const graph::Features& all, graph::FeatureId id) {
  const graph::Feature* f = all.find(id);
  if (f == nullptr) return "feature #" + std::to_string(id.v) + ", which does not exist";
  return "#" + std::to_string(id.v) + (f->name.empty() ? "" : " \"" + f->name + "\"");
}
```
<!-- context:end -->

## Connections
- [[FeatureId]] - `references` [EXTRACTED]
- [[Features_8]] - `references` [EXTRACTED]
- [[Features]] - `references` [INFERRED]
- [[features.cpp]] - `contains` [EXTRACTED]
- [[string_101]] - `references` [EXTRACTED]
- [[write_text()_1]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_53
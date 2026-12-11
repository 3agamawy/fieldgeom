---
source_file: "src/graph/feature.cpp"
type: "code"
community: "Fixture Part Writers"
location: "L411"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Fixture_Part_Writers
---

# count_references()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[feature.cpp]] · [src/graph/feature.cpp:411](vscode://file/C:/Users/3agamawy/fieldgeom/src/graph/feature.cpp:411)

```cpp
ReferenceCount count_references(const Features& features, const Graph& graph) {
  ReferenceCount out;
  for (const Feature& f : features.list) {
    for (const FaceRef& r : f.inputs) {
      switch (resolve(features, graph, r).how) {
        case Found::ByName:
          ++out.by_name;
          break;
        case Found::Waiting:
          ++out.waiting;
          break;
        case Found::Missing:
          ++out.missing;
          break;
        case Found::NotFound:
          ++out.not_found;
          break;
      }
    }
  }
  return out;
}
```
<!-- context:end -->

## Connections
- [[Features_6]] - `references` [EXTRACTED]
- [[Graph]] - `references` [EXTRACTED]
- [[ReferenceCount]] - `references` [EXTRACTED]
- [[feature.cpp]] - `contains` [EXTRACTED]
- [[resolve()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Fixture_Part_Writers
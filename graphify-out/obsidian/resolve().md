---
source_file: "src/graph/feature.cpp"
type: "code"
community: "Fixture Part Writers"
location: "L359"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Fixture_Part_Writers
---

# resolve()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[feature.cpp]] · [src/graph/feature.cpp:359](vscode://file/C:/Users/3agamawy/fieldgeom/src/graph/feature.cpp:359)

```cpp
Resolved resolve(const Features& features, const Graph& graph, const FaceRef& ref) {
  Resolved out;
  const Feature* f = features.find(ref.feature);
  if (f == nullptr) {
    return out;
  }
  bool waiting = f->suppressed;
  for (const NodeId maker : f->makers) {
    const Node* n = graph.find(maker);
    waiting = waiting || (n != nullptr && n->suppressed);
  }
  bool any = false;
  bool gone = false;
  for (const FaceName& name : f->faces) {
    if (name.role != ref.role || (ref.number != 0 && name.number != ref.number)) {
      continue;
    }
    any = true;
    const Node* n = graph.find(name.origin.node);
    if (n == nullptr) {
      gone = true;
      continue;
    }
    waiting = waiting || n->suppressed;
    out.faces.push_back(name.origin);
  }
  if (!any) {
    return out;
  }
  if (gone) {
    out.faces.clear();
    out.how = Found::Missing;
    return out;
  }
  out.how = waiting ? Found::Waiting : Found::ByName;
  return out;
}
```
<!-- context:end -->

## Connections
- [[FaceRef]] - `references` [EXTRACTED]
- [[Features_6]] - `references` [EXTRACTED]
- [[Features]] - `references` [INFERRED]
- [[Graph]] - `references` [EXTRACTED]
- [[Resolved]] - `references` [EXTRACTED]
- [[count_references()]] - `calls` [EXTRACTED]
- [[feature.cpp]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Fixture_Part_Writers
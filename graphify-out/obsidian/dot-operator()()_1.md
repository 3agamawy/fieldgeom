---
source_file: "src/graph/history.cpp"
type: "code"
community: "Surface and Curve Kinds"
location: "L15"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Surface_and_Curve_Kinds
---

# .operator()()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[history.cpp]] · [src/graph/history.cpp:15](vscode://file/C:/Users/3agamawy/fieldgeom/src/graph/history.cpp:15)

```cpp
  std::string operator()(const SetParam& c) const {
    if (shape.graph.find_param(c.id) == nullptr) {
      return "there is no parameter #" + std::to_string(c.id.v);
    }
    if (!std::isfinite(c.value)) {
      return "the new value is not a finite number";
    }
    shape.graph = shape.graph.with_param(c.id, c.value);
    return {};
  }
```
<!-- context:end -->

## Connections
- [[AddDatum]] - `references` [EXTRACTED]
- [[AddNode]] - `references` [EXTRACTED]
- [[Apply]] - `method` [EXTRACTED]
- [[DeclareFeature]] - `references` [EXTRACTED]
- [[RemoveDatum]] - `references` [EXTRACTED]
- [[RemoveFeature]] - `references` [EXTRACTED]
- [[RemoveNode]] - `references` [EXTRACTED]
- [[SetFeature]] - `references` [EXTRACTED]
- [[SetNode]] - `references` [EXTRACTED]
- [[SetParam]] - `references` [EXTRACTED]
- [[SetRoot]] - `references` [EXTRACTED]
- [[SetSuppressed]] - `references` [EXTRACTED]
- [[string_45]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Surface_and_Curve_Kinds
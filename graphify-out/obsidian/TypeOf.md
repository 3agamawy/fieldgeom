---
source_file: "src/graph/history.cpp"
type: "code"
community: "Surface and Curve Kinds"
location: "L114"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Surface_and_Curve_Kinds
---

# TypeOf

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[history.cpp]] · [src/graph/history.cpp:114](vscode://file/C:/Users/3agamawy/fieldgeom/src/graph/history.cpp:114)

```cpp
struct TypeOf {
  std::string_view operator()(const SetParam&) const { return "graph.set_param"; }
  std::string_view operator()(const AddNode&) const { return "graph.add_node"; }
  std::string_view operator()(const SetNode&) const { return "graph.set_node"; }
  std::string_view operator()(const SetSuppressed&) const { return "graph.suppress"; }
  std::string_view operator()(const RemoveNode&) const { return "graph.remove_node"; }
  std::string_view operator()(const SetRoot&) const { return "graph.set_root"; }
  std::string_view operator()(const DeclareFeature&) const { return "feature.declare"; }
  std::string_view operator()(const SetFeature&) const { return "feature.set"; }
  std::string_view operator()(const RemoveFeature&) const { return "feature.remove"; }
  std::string_view operator()(const AddDatum&) const { return "datum.add"; }
  std::string_view operator()(const RemoveDatum&) const { return "datum.remove"; }
};
```
<!-- context:end -->

## Connections
- [[dot-operator()()]] - `method` [EXTRACTED]
- [[history.cpp]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Surface_and_Curve_Kinds
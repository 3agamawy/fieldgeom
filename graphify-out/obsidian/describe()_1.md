---
source_file: "src/compile/compile.cpp"
type: "code"
community: "B-rep Topology Types"
location: "L34"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/B-rep_Topology_Types
---

# describe()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[compile.cpp]] · [src/compile/compile.cpp:34](vscode://file/C:/Users/3agamawy/fieldgeom/src/compile/compile.cpp:34)

```cpp
std::string describe(const Node& n) {
  std::string s = std::string(graph::kind_name(n.kind)) + " #" + std::to_string(n.id.v);
  if (!n.name.empty()) {
    s += " \"" + n.name + "\"";
  }
  return s;
}
```
<!-- context:end -->

## Connections
- [[dot-face_set()]] - `calls` [EXTRACTED]
- [[dot-primitive()]] - `calls` [EXTRACTED]
- [[dot-sizes()]] - `calls` [EXTRACTED]
- [[dot-transform_of()]] - `calls` [EXTRACTED]
- [[Node_4]] - `references` [EXTRACTED]
- [[compile.cpp]] - `contains` [EXTRACTED]
- [[string_21]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/B-rep_Topology_Types
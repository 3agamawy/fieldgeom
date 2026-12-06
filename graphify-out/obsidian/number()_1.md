---
source_file: "src/prim/primitive.cpp"
type: "code"
community: "B-rep Topology Types"
location: "L197"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/B-rep_Topology_Types
---

# number()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[primitive.cpp]] · [src/prim/primitive.cpp:197](vscode://file/C:/Users/3agamawy/fieldgeom/src/prim/primitive.cpp:197)

```cpp
std::string number(double x) {
  char buffer[40];
  std::snprintf(buffer, sizeof buffer, "%.17g", x);
  return buffer;
}
```
<!-- context:end -->

## Connections
- [[check()]] - `calls` [EXTRACTED]
- [[primitive.cpp]] - `contains` [EXTRACTED]
- [[size_error()]] - `calls` [EXTRACTED]
- [[string_16]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/B-rep_Topology_Types
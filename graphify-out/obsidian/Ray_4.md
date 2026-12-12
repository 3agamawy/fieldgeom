---
source_file: "src/brep/trim.cpp"
type: "code"
community: "Community 315"
location: "L22"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_315
---

# Ray

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[trim.cpp]] · [src/brep/trim.cpp:22](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/trim.cpp:22)

```cpp
  // Arc: on a sphere. Tube and Rim: arcs on a torus, about the tube and about the axis.
  enum class Kind : std::uint8_t { Ray, Ruling, Arc, Tube, Rim };
```
<!-- context:end -->

## Connections
- [[Kind_1]] - `case_of` [EXTRACTED]
- [[TEST()_25]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_315
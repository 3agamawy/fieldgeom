---
source_file: "src/feature/recognise.cpp"
type: "code"
community: "Community 238"
location: "L65"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_238
---

# Rim

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[recognise.cpp]] · [src/feature/recognise.cpp:65](vscode://file/C:/Users/3agamawy/fieldgeom/src/feature/recognise.cpp:65)

```cpp
struct Rim {
  double w = 0.0;     // where on the axis
  double span = 0.0;  // the angle its edges cover together
  std::vector<std::uint32_t> edges;
  std::vector<std::uint32_t> beyond;  // the faces on the other side
};
```
<!-- context:end -->

## Connections
- [[dot-end()]] - `references` [EXTRACTED]
- [[Wall_1]] - `references` [EXTRACTED]
- [[beyond]] - `defines` [EXTRACTED]
- [[edges_2]] - `defines` [EXTRACTED]
- [[recognise.cpp]] - `contains` [EXTRACTED]
- [[span_49]] - `defines` [EXTRACTED]
- [[uint32_t_44]] - `references` [EXTRACTED]
- [[vector_74]] - `references` [EXTRACTED]
- [[w_3]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_238
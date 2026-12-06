---
source_file: "src/brep/check.cpp"
type: "code"
community: "Community 140"
location: "L31"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_140
---

# vertex_seen

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[brepcheck.cpp]] · [src/brep/check.cpp:31](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/check.cpp:31)

```cpp
  std::vector<std::uint32_t> forward;     // per edge: uses in the edge's own direction
  std::vector<std::uint32_t> first_face;  // per edge: local index of the first face using it
  std::vector<std::uint8_t> vertex_seen;
```
<!-- context:end -->

## Connections
- [[Scratch_1]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_140
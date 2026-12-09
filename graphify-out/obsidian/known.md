---
source_file: "tests/ray_test.cpp"
type: "code"
community: "Community 315"
location: "L29"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_315
---

# Known

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[ray_test.cpp]] · [tests/ray_test.cpp:29](vscode://file/C:/Users/3agamawy/fieldgeom/tests/ray_test.cpp:29)

```cpp
struct Known {
  const char* file;
  Vec3 centre;
  double reach;  // a ball of this radius around the centre holds the part
  Formula formula;
};
```
<!-- context:end -->

## Connections
- [[Formula_10]] - `references` [EXTRACTED]
- [[Vec3]] - `references` [EXTRACTED]
- [[centre_6]] - `defines` [EXTRACTED]
- [[file_2]] - `defines` [EXTRACTED]
- [[formula_11]] - `defines` [EXTRACTED]
- [[known()]] - `references` [EXTRACTED]
- [[ray_test.cpp]] - `contains` [EXTRACTED]
- [[reach_4]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_315
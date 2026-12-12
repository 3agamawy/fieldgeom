---
source_file: "src/feature/check.cpp"
type: "code"
community: "Community 334"
location: "L70"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_334
---

# LeafTally

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[featurecheck.cpp]] · [src/feature/check.cpp:70](vscode://file/C:/Users/3agamawy/fieldgeom/src/feature/check.cpp:70)

```cpp
struct LeafTally {
  bool sampled = false;  // false: the leaf has no box to take points from
  std::vector<Tally> faces;
};
```
<!-- context:end -->

## Connections
- [[dot-sampled_leaf()]] - `references` [EXTRACTED]
- [[Checker]] - `references` [EXTRACTED]
- [[Tally_2]] - `references` [EXTRACTED]
- [[faces_14]] - `defines` [EXTRACTED]
- [[featurecheck.cpp]] - `contains` [EXTRACTED]
- [[sample_leaf()]] - `references` [EXTRACTED]
- [[sampled]] - `defines` [EXTRACTED]
- [[vector_102]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_334
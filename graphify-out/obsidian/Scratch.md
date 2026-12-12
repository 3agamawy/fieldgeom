---
source_file: "src/eval/reference.cpp"
type: "code"
community: "Community 51"
location: "L130"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_51
---

# Scratch

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[reference.cpp]] · [src/eval/reference.cpp:130](vscode://file/C:/Users/3agamawy/fieldgeom/src/eval/reference.cpp:130)

```cpp
// Scratch space, so that a batch does not allocate per point.
struct Scratch {
  std::vector<LeafSample> samples;
  std::vector<Slot> at_point;
  std::vector<Slot> over_box;
  std::vector<double> away;  // by leaf: away_from()
};
```
<!-- context:end -->

## Connections
- [[LeafSample]] - `references` [EXTRACTED]
- [[Slot_2]] - `references` [EXTRACTED]
- [[at_point]] - `defines` [EXTRACTED]
- [[away_1]] - `defines` [EXTRACTED]
- [[evaluate_with()]] - `references` [EXTRACTED]
- [[over_box]] - `defines` [EXTRACTED]
- [[reference.cpp]] - `contains` [EXTRACTED]
- [[samples_6]] - `defines` [EXTRACTED]
- [[vector_131]] - `references` [EXTRACTED]
- [[witness()]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_51
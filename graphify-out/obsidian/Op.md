---
source_file: "src/graph/fingerprint.cpp"
type: "code"
community: "Community 344"
location: "L20"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_344
---

# Op

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[graphfingerprint.cpp]] · [src/graph/fingerprint.cpp:20](vscode://file/C:/Users/3agamawy/fieldgeom/src/graph/fingerprint.cpp:20)

```cpp
// The graph as a tree, with every transform and scale carried down into the primitives.
enum class Op : std::uint8_t { Leaf, Min, Max, Negate, Grow };
```
<!-- context:end -->

## Connections
- [[Grow_1]] - `case_of` [EXTRACTED]
- [[Leaf_16]] - `case_of` [EXTRACTED]
- [[Max_1]] - `case_of` [EXTRACTED]
- [[Min_1]] - `case_of` [EXTRACTED]
- [[Negate]] - `case_of` [EXTRACTED]
- [[Term]] - `references` [EXTRACTED]
- [[graphfingerprint.cpp]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_344
---
source_file: "tests/view_test.cpp"
type: "code"
community: "Community 412"
location: "L114"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_412
---

# Counts

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[view_test.cpp]] · [tests/view_test.cpp:114](vscode://file/C:/Users/3agamawy/fieldgeom/tests/view_test.cpp:114)

```cpp
struct Counts {
  std::uint64_t pixels = 0;
  std::uint64_t missed = 0;   // the reference hits for certain, the view shows nothing
  std::uint64_t made_up = 0;  // the reference misses for certain, the view certifies a hit
  std::uint64_t too_far = 0;  // certified, and certainly farther from the surface than stated
  std::uint64_t off = 0;      // certified by both, and the view stopped behind the reference
  std::uint64_t certified = 0;
  std::uint64_t not_proven = 0;
  std::uint64_t open = 0;
};
```
<!-- context:end -->

## Connections
- [[certified_4]] - `defines` [EXTRACTED]
- [[judge()]] - `references` [EXTRACTED]
- [[made_up]] - `defines` [EXTRACTED]
- [[missed]] - `defines` [EXTRACTED]
- [[not_proven_1]] - `defines` [EXTRACTED]
- [[off_8]] - `defines` [EXTRACTED]
- [[open_13]] - `defines` [EXTRACTED]
- [[pixels_1]] - `defines` [EXTRACTED]
- [[too_far]] - `defines` [EXTRACTED]
- [[uint64_t_55]] - `references` [EXTRACTED]
- [[view_test.cpp]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_412
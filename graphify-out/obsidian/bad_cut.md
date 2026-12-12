---
source_file: "tests/view_test.cpp"
type: "code"
community: "Community 419"
location: "L251"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_419
---

# bad_cut

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[view_test.cpp]] · [tests/view_test.cpp:251](vscode://file/C:/Users/3agamawy/fieldgeom/tests/view_test.cpp:251)

```cpp
  std::uint64_t missed = 0;  // the reference hits or starts in the material, the view shows nothing
  std::uint64_t made_up = 0;  // the reference meets nothing on the kept side, the view shows a hit
  std::uint64_t bad_cut = 0;  // shown as on the cut: not on the plane, or not in the material
```
<!-- context:end -->

## Connections
- [[CutCounts]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_419
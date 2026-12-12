---
source_file: "tests/view_test.cpp"
type: "code"
community: "Community 419"
location: "L254"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_419
---

# on_cut

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[view_test.cpp]] · [tests/view_test.cpp:254](vscode://file/C:/Users/3agamawy/fieldgeom/tests/view_test.cpp:254)

```cpp
  std::uint64_t not_cut = 0;  // the reference starts in the material, the view shows something else
  std::uint64_t behind = 0;   // certified by both, and the view stopped behind the reference
  std::uint64_t on_cut = 0;
```
<!-- context:end -->

## Connections
- [[CutCounts]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_419
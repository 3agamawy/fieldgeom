---
source_file: "tests/view_test.cpp"
type: "code"
community: "Community 419"
location: "L247"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_419
---

# CutCounts

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[view_test.cpp]] · [tests/view_test.cpp:247](vscode://file/C:/Users/3agamawy/fieldgeom/tests/view_test.cpp:247)

```cpp
// The witnesses of a cell by cell.
// The same judgement with a cut: the reference follows each ray from where it enters the side
// that is kept to where it leaves it.
struct CutCounts {
  std::uint64_t pixels = 0;
  std::uint64_t missed = 0;  // the reference hits or starts in the material, the view shows nothing
  std::uint64_t made_up = 0;  // the reference meets nothing on the kept side, the view shows a hit
  std::uint64_t bad_cut = 0;  // shown as on the cut: not on the plane, or not in the material
  std::uint64_t not_cut = 0;  // the reference starts in the material, the view shows something else
  std::uint64_t behind = 0;   // certified by both, and the view stopped behind the reference
  std::uint64_t on_cut = 0;
  std::uint64_t certified = 0;
};
```
<!-- context:end -->

## Connections
- [[bad_cut]] - `defines` [EXTRACTED]
- [[behind]] - `defines` [EXTRACTED]
- [[certified_5]] - `defines` [EXTRACTED]
- [[judge()]] - `references` [EXTRACTED]
- [[made_up_1]] - `defines` [EXTRACTED]
- [[missed_1]] - `defines` [EXTRACTED]
- [[not_cut]] - `defines` [EXTRACTED]
- [[on_cut_1]] - `defines` [EXTRACTED]
- [[pixels_2]] - `defines` [EXTRACTED]
- [[uint64_t_58]] - `references` [EXTRACTED]
- [[view_test.cpp]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_419
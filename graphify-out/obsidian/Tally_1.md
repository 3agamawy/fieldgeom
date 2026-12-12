---
source_file: "bench/surface_paths.cpp"
type: "code"
community: "Community 387"
location: "L203"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_387
---

# Tally

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[surface_paths.cpp]] · [bench/surface_paths.cpp:203](vscode://file/C:/Users/3agamawy/fieldgeom/bench/surface_paths.cpp:203)

```cpp
struct Tally {
  std::uint64_t pixels = 0;
  std::uint64_t judged = 0;  // the reference's ray is certain
  std::uint64_t meets = 0;   // of them: it meets the part
  std::uint64_t open = 0;
  std::uint64_t closed = 0;
  std::uint64_t astray = 0;
  std::uint64_t through = 0;
  // By the path's own label.
  std::uint64_t shown = 0;
  std::uint64_t shown_wrong = 0;  // shown as certain, and closed, astray or through
  std::uint64_t not_proven = 0;
  std::uint64_t no_claim = 0;
  Tally& operator+=(const Tally& o) {
    pixels += o.pixels;
    judged += o.judged;
    meets += o.meets;
    open += o.open;
    closed += o.closed;
    astray += o.astray;
    through += o.through;
    shown += o.shown;
    shown_wrong += o.shown_wrong;
    not_proven += o.not_proven;
    no_claim += o.no_claim;
    return *this;
  }
};
```
<!-- context:end -->

## Connections
- [[dot-operator+=()_1]] - `method` [EXTRACTED]
- [[astray]] - `defines` [EXTRACTED]
- [[closed_6]] - `defines` [EXTRACTED]
- [[judged]] - `defines` [EXTRACTED]
- [[judged()]] - `references` [EXTRACTED]
- [[meets_2]] - `defines` [EXTRACTED]
- [[no_claim]] - `defines` [EXTRACTED]
- [[not_proven]] - `defines` [EXTRACTED]
- [[open_12]] - `defines` [EXTRACTED]
- [[pixels]] - `defines` [EXTRACTED]
- [[print()_1]] - `references` [EXTRACTED]
- [[shown_5]] - `defines` [EXTRACTED]
- [[shown_wrong]] - `defines` [EXTRACTED]
- [[surface_paths.cpp]] - `contains` [EXTRACTED]
- [[through_3]] - `defines` [EXTRACTED]
- [[uint64_t_49]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_387
---
source_file: "tests/view_test.cpp"
type: "code"
community: "Community 413"
location: "L385"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_413
---

# on_far

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[view_test.cpp]] · [tests/view_test.cpp:385](vscode://file/C:/Users/3agamawy/fieldgeom/tests/view_test.cpp:385)

```cpp
  std::uint64_t outside = 0;    // a line that is neither an edge of the face nor touches the hole
  std::uint64_t on_far = 0;     // a line on a witness farther than its footprint from every edge
```
<!-- context:end -->

## Connections
- [[EndCounts]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_413
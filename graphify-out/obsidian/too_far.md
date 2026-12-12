---
source_file: "tests/view_test.cpp"
type: "code"
community: "Community 412"
location: "L118"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_412
---

# too_far

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[view_test.cpp]] · [tests/view_test.cpp:118](vscode://file/C:/Users/3agamawy/fieldgeom/tests/view_test.cpp:118)

```cpp
  std::uint64_t missed = 0;   // the reference hits for certain, the view shows nothing
  std::uint64_t made_up = 0;  // the reference misses for certain, the view certifies a hit
  std::uint64_t too_far = 0;  // certified, and certainly farther from the surface than stated
```
<!-- context:end -->

## Connections
- [[Counts]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_412
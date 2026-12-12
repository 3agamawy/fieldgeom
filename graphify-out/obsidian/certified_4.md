---
source_file: "tests/view_test.cpp"
type: "code"
community: "Community 412"
location: "L120"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_412
---

# certified

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[view_test.cpp]] · [tests/view_test.cpp:120](vscode://file/C:/Users/3agamawy/fieldgeom/tests/view_test.cpp:120)

```cpp
  std::uint64_t too_far = 0;  // certified, and certainly farther from the surface than stated
  std::uint64_t off = 0;      // certified by both, and the view stopped behind the reference
  std::uint64_t certified = 0;
```
<!-- context:end -->

## Connections
- [[Counts]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_412
---
source_file: "tests/view_test.cpp"
type: "code"
community: "Community 413"
location: "L388"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_413
---

# worst_round

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[view_test.cpp]] · [tests/view_test.cpp:388](vscode://file/C:/Users/3agamawy/fieldgeom/tests/view_test.cpp:388)

```cpp
  std::uint64_t missing = 0;    // no line on a witness with an edge within 0.9 footprints
  double worst_straight = 0.0;  // how far a line was from its straight edge, mm
  double worst_round = 0.0;     // ... from touching the hole, mm
```
<!-- context:end -->

## Connections
- [[EndCounts]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_413
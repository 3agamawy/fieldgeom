---
source_file: "tests/stock_test.cpp"
type: "code"
community: "Community 170"
location: "L22"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_170
---

# Scene

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[stock_test.cpp]] · [tests/stock_test.cpp:22](vscode://file/C:/Users/3agamawy/fieldgeom/tests/stock_test.cpp:22)

```cpp
// A cube of 40 mm cut by a bull nose and then by a ball end: level, upright and slanted moves,
// grooves that cross, and a plunge.
struct Scene {
  process::Stock stock;
  std::vector<sweep::Move> first;
  std::vector<sweep::Move> second;
};
```
<!-- context:end -->

## Connections
- [[Move_4]] - `references` [EXTRACTED]
- [[Stock]] - `references` [EXTRACTED]
- [[crossing_cuts()]] - `references` [EXTRACTED]
- [[first_4]] - `defines` [EXTRACTED]
- [[plain_swept()]] - `references` [EXTRACTED]
- [[second]] - `defines` [EXTRACTED]
- [[stock_1]] - `defines` [EXTRACTED]
- [[stock_test.cpp]] - `contains` [EXTRACTED]
- [[vector_44]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_170
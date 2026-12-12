---
source_file: "tests/budget_test.cpp"
type: "code"
community: "Community 271"
location: "L56"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_271
---

# Heavy

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[budget_test.cpp]] · [tests/budget_test.cpp:56](vscode://file/C:/Users/3agamawy/fieldgeom/tests/budget_test.cpp:56)

```cpp
// A heavy sweep: a cube of 100 mm under 2,000 moves of a ball end, and points all over it.
struct Heavy {
  std::shared_ptr<const compile::Program> program;
  std::vector<Vec3> points;
  std::vector<eval::Sample> whole;  // the answers of one run without limits
};
```
<!-- context:end -->

## Connections
- [[Program]] - `references` [EXTRACTED]
- [[Sample_29]] - `references` [EXTRACTED]
- [[Vec3]] - `references` [EXTRACTED]
- [[budget_test.cpp]] - `contains` [EXTRACTED]
- [[heavy()]] - `references` [EXTRACTED]
- [[points_17]] - `defines` [EXTRACTED]
- [[program_7]] - `defines` [EXTRACTED]
- [[shared_ptr_29]] - `references` [EXTRACTED]
- [[vector_93]] - `references` [EXTRACTED]
- [[whole]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_271
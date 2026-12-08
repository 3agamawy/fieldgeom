---
source_file: "tests/boundary_test.cpp"
type: "code"
community: "Community 247"
location: "L50"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_247
---

# .Quick()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[boundary_test.cpp]] · [tests/boundary_test.cpp:50](vscode://file/C:/Users/3agamawy/fieldgeom/tests/boundary_test.cpp:50)

```cpp
  explicit Quick(const fg::compile::Program& program) {
    std::string why;
    EXPECT_TRUE(fg::compile::make_formula(program, formula, why)) << why;
  }
```
<!-- context:end -->

## Connections
- [[Program]] - `references` [EXTRACTED]
- [[Quick]] - `method` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_247
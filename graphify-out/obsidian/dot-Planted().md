---
source_file: "tests/budget_test.cpp"
type: "code"
community: "Community 271"
location: "L24"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_271
---

# .Planted()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[budget_test.cpp]] · [tests/budget_test.cpp:24](vscode://file/C:/Users/3agamawy/fieldgeom/tests/budget_test.cpp:24)

```cpp
  explicit Planted(std::shared_ptr<const compile::Program> program)
      : inner_(eval::make_reference_evaluator(std::move(program))) {}
```
<!-- context:end -->

## Connections
- [[Planted]] - `method` [EXTRACTED]
- [[Program]] - `references` [EXTRACTED]
- [[shared_ptr_29]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_271
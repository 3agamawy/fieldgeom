---
source_file: "tests/scan_test.cpp"
type: "code"
community: "Community 366"
location: "L28"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_366
---

# Part

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[scan_test.cpp]] · [tests/scan_test.cpp:28](vscode://file/C:/Users/3agamawy/fieldgeom/tests/scan_test.cpp:28)

```cpp
struct Part {
  std::shared_ptr<const fg::compile::Program> program;
  std::unique_ptr<fg::eval::Evaluator> evaluator;
};
```
<!-- context:end -->

## Connections
- [[Evaluator]] - `references` [EXTRACTED]
- [[Program]] - `references` [EXTRACTED]
- [[evaluator_5]] - `defines` [EXTRACTED]
- [[made()_3]] - `references` [EXTRACTED]
- [[points_of()_1]] - `references` [EXTRACTED]
- [[program_13]] - `defines` [EXTRACTED]
- [[scan_of()]] - `references` [EXTRACTED]
- [[scan_test.cpp]] - `contains` [EXTRACTED]
- [[shared_ptr_41]] - `references` [EXTRACTED]
- [[unique_ptr_16]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_366
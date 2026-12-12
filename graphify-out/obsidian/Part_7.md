---
source_file: "tests/view_test.cpp"
type: "code"
community: "Community 397"
location: "L32"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_397
---

# Part

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[view_test.cpp]] · [tests/view_test.cpp:32](vscode://file/C:/Users/3agamawy/fieldgeom/tests/view_test.cpp:32)

```cpp
struct Part {
  std::string name;
  std::shared_ptr<const fg::compile::Program> program;
  std::unique_ptr<fg::eval::Evaluator> evaluator;
};
```
<!-- context:end -->

## Connections
- [[Evaluator]] - `references` [EXTRACTED]
- [[Program]] - `references` [EXTRACTED]
- [[block()]] - `references` [EXTRACTED]
- [[evaluator_6]] - `defines` [EXTRACTED]
- [[from_file()]] - `references` [EXTRACTED]
- [[judge()]] - `references` [EXTRACTED]
- [[made()_4]] - `references` [EXTRACTED]
- [[name_37]] - `defines` [EXTRACTED]
- [[plate()]] - `references` [EXTRACTED]
- [[program_14]] - `defines` [EXTRACTED]
- [[ring()_1]] - `references` [EXTRACTED]
- [[shared_ptr_44]] - `references` [EXTRACTED]
- [[string_107]] - `references` [EXTRACTED]
- [[unique_ptr_18]] - `references` [EXTRACTED]
- [[view_test.cpp]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_397
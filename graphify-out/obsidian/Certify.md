---
source_file: "include/fieldgeom/eval/evaluator.h"
type: "code"
community: "Community 263"
location: "L63"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_263
---

# Certify

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::eval::Certify` · in [[evaluator.h]] · [include/fieldgeom/eval/evaluator.h:63](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/eval/evaluator.h:63)

```cpp
// None: report what min and max give by themselves. Witness: also try the witness check
// (section 6.2), which turns many bounds into certified distances. Exact is reserved: until the
// search behind it exists it behaves like Witness.
enum class Certify : std::uint8_t { None, Witness, Exact };
```
<!-- context:end -->

## Connections
- [[dot-ask()]] - `references` [EXTRACTED]
- [[EvalOptions]] - `references` [EXTRACTED]
- [[Exact_6]] - `case_of` [EXTRACTED]
- [[None_2]] - `case_of` [EXTRACTED]
- [[Witness_4]] - `case_of` [EXTRACTED]
- [[evaluator.h]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_263
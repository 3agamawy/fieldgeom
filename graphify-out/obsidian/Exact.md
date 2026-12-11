---
source_file: "tests/interval_test.cpp"
type: "code"
community: "Community 267"
location: "L60"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_267
---

# Exact

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[interval_test.cpp]] · [tests/interval_test.cpp:60](vscode://file/C:/Users/3agamawy/fieldgeom/tests/interval_test.cpp:60)

```cpp
// The exact value is `rounded + err`, where only the sign of `err` is needed and its size is at
// most half a unit in the last place of `rounded`.
struct Exact {
  double rounded;
  int err_sign;
};
```
<!-- context:end -->

## Connections
- [[19. Exact Euclidean distance through Boolean cuts, by intersection-curve witnesses]] - `references` [INFERRED]
- [[encloses()]] - `references` [EXTRACTED]
- [[err_sign]] - `defines` [EXTRACTED]
- [[exact_product()]] - `references` [EXTRACTED]
- [[exact_quotient()]] - `references` [EXTRACTED]
- [[exact_sqrt()]] - `references` [EXTRACTED]
- [[exact_sum()_1]] - `references` [EXTRACTED]
- [[interval_test.cpp]] - `contains` [EXTRACTED]
- [[rounded_1]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_267
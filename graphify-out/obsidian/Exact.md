---
source_file: "tests/interval_math_test.cpp"
type: "code"
community: "Community 95"
location: "L44"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_95
---

# Exact

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[interval_math_test.cpp]] · [tests/interval_math_test.cpp:44](vscode://file/C:/Users/3agamawy/fieldgeom/tests/interval_math_test.cpp:44)

```cpp
// The exact result of one operation on two numbers, as the two floats next to it: the largest one
// that is not above it, and the smallest one that is not below it. `known`: false where the exact
// result cannot be told this way (an overflow, or a remainder too small to be a float).
template <class R>
struct Exact {
  R down = 0;
  R up = 0;
  bool known = false;
};
```
<!-- context:end -->

## Connections
- [[around()_1]] - `references` [EXTRACTED]
- [[down_1]] - `defines` [EXTRACTED]
- [[exact()]] - `references` [EXTRACTED]
- [[exact_high()]] - `references` [EXTRACTED]
- [[exact_low()]] - `references` [EXTRACTED]
- [[interval_math_test.cpp]] - `contains` [EXTRACTED]
- [[known_6]] - `defines` [EXTRACTED]
- [[up_4]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_95
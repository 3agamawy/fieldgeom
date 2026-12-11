---
source_file: "tests/field_apart_test.cpp"
type: "code"
community: "Community 105"
location: "L96"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_105
---

# same_bits()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[field_apart_test.cpp]] · [tests/field_apart_test.cpp:96](vscode://file/C:/Users/3agamawy/fieldgeom/tests/field_apart_test.cpp:96)

```cpp
bool same_bits(double a, double b) { return std::memcmp(&a, &b, sizeof a) == 0; }
```
<!-- context:end -->

## Connections
- [[field_apart_test.cpp]] - `contains` [EXTRACTED]
- [[same_numbers()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_105
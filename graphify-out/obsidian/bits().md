---
source_file: "tests/service_test.cpp"
type: "code"
community: "Community 43"
location: "L155"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_43
---

# bits()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[service_test.cpp]] · [tests/service_test.cpp:155](vscode://file/C:/Users/3agamawy/fieldgeom/tests/service_test.cpp:155)

```cpp
std::uint64_t bits(double v) { return std::bit_cast<std::uint64_t>(v); }
```
<!-- context:end -->

## Connections
- [[dot-same()_1]] - `calls` [EXTRACTED]
- [[TEST_F()]] - `calls` [EXTRACTED]
- [[service_test.cpp]] - `contains` [EXTRACTED]
- [[uint64_t_57]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_43
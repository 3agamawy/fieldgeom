---
source_file: "tests/service_test.cpp"
type: "code"
community: "Community 43"
location: "L145"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_43
---

# bits()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[service_test.cpp]] · [tests/service_test.cpp:145](vscode://file/C:/Users/3agamawy/fieldgeom/tests/service_test.cpp:145)

```cpp
std::uint64_t bits(double v) { return std::bit_cast<std::uint64_t>(v); }
```
<!-- context:end -->

## Connections
- [[TEST_F()]] - `calls` [EXTRACTED]
- [[service_test.cpp]] - `contains` [EXTRACTED]
- [[uint64_t_32]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_43
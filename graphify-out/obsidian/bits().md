---
source_file: "tests/shape_test.cpp"
type: "code"
community: "Community 329"
location: "L32"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_329
---

# bits()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[shape_test.cpp]] · [tests/shape_test.cpp:32](vscode://file/C:/Users/3agamawy/fieldgeom/tests/shape_test.cpp:32)

```cpp
std::uint64_t bits(double v) { return std::bit_cast<std::uint64_t>(v); }
```
<!-- context:end -->

## Connections
- [[TEST()_24]] - `calls` [EXTRACTED]
- [[same_bits()_1]] - `calls` [EXTRACTED]
- [[shape_test.cpp]] - `contains` [EXTRACTED]
- [[uint64_t_28]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_329
---
source_file: "src/view/witness.cpp"
type: "code"
community: "Community 333"
location: "L536"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_333
---

# Key

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[witness.cpp]] · [src/view/witness.cpp:536](vscode://file/C:/Users/3agamawy/fieldgeom/src/view/witness.cpp:536)

```cpp
  struct Key {
    std::uint8_t op = 0;
    std::uint32_t a = 0;
    std::uint32_t b = 0;
    double lo = 0.0;
    double hi = 0.0;
    friend auto operator<=>(const Key&, const Key&) = default;
  };
```
<!-- context:end -->

## Connections
- [[Shapes]] - `contains` [EXTRACTED]
- [[a_8]] - `defines` [EXTRACTED]
- [[b_7]] - `defines` [EXTRACTED]
- [[hi_20]] - `defines` [EXTRACTED]
- [[lo_21]] - `defines` [EXTRACTED]
- [[op_10]] - `defines` [EXTRACTED]
- [[uint32_t_70]] - `references` [EXTRACTED]
- [[uint8_t_14]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_333
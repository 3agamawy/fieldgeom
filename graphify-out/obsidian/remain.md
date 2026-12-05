---
source_file: "tests/part21_test.cpp"
type: "code"
community: "Damage Records"
location: "L453"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Damage_Records
---

# remain

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[part21_test.cpp]] · [tests/part21_test.cpp:453](vscode://file/C:/Users/3agamawy/fieldgeom/tests/part21_test.cpp:453)

```cpp
  std::uint32_t line;                 // its line
  std::uint64_t id;                   // its instance, 0 for none
  std::vector<std::uint64_t> remain;  // ids of the instances that must survive
```
<!-- context:end -->

## Connections
- [[Damage]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Damage_Records
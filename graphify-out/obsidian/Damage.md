---
source_file: "tests/part21_test.cpp"
type: "code"
community: "Damage Records"
location: "L447"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Damage_Records
---

# Damage

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[part21_test.cpp]] · [tests/part21_test.cpp:447](vscode://file/C:/Users/3agamawy/fieldgeom/tests/part21_test.cpp:447)

```cpp
struct Damage {
  const char* name;
  const char* data;                   // goes between the standard head and tail
  const char* code;                   // the diagnostic expected
  std::uint32_t line;                 // its line
  std::uint64_t id;                   // its instance, 0 for none
  std::vector<std::uint64_t> remain;  // ids of the instances that must survive
};
```
<!-- context:end -->

## Connections
- [[code_5]] - `defines` [EXTRACTED]
- [[data_1]] - `defines` [EXTRACTED]
- [[id_11]] - `defines` [EXTRACTED]
- [[line_4]] - `defines` [EXTRACTED]
- [[name_22]] - `defines` [EXTRACTED]
- [[part21_test.cpp]] - `contains` [EXTRACTED]
- [[remain]] - `defines` [EXTRACTED]
- [[uint32_t_32]] - `references` [EXTRACTED]
- [[uint64_t_26]] - `references` [EXTRACTED]
- [[vector_31]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Damage_Records
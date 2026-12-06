---
source_file: "src/eval/reference.cpp"
type: "code"
community: "Diagnostics Test Helpers"
location: "L37"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Diagnostics_Test_Helpers
---

# Slot

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[reference.cpp]] · [src/eval/reference.cpp:37](vscode://file/C:/Users/3agamawy/fieldgeom/src/eval/reference.cpp:37)

```cpp
struct Slot {
  Interval f;
  bool lower_ok = false;
  bool upper_ok = false;
  std::uint32_t winner = 0;  // the leaf that decides the value
  bool took_b = false;       // Min and Max: the winner is under operand b
  bool flipped = false;      // an odd number of Neg between the winner and here
};
```
<!-- context:end -->

## Connections
- [[Interval]] - `references` [EXTRACTED]
- [[Scratch]] - `references` [EXTRACTED]
- [[f_1]] - `defines` [EXTRACTED]
- [[flipped]] - `defines` [EXTRACTED]
- [[lower_ok_2]] - `defines` [EXTRACTED]
- [[max_of()]] - `references` [EXTRACTED]
- [[min_of()]] - `references` [EXTRACTED]
- [[neg_of()]] - `references` [EXTRACTED]
- [[offset_of()]] - `references` [EXTRACTED]
- [[reference.cpp]] - `contains` [EXTRACTED]
- [[run()_3]] - `references` [EXTRACTED]
- [[took_b]] - `defines` [EXTRACTED]
- [[uint32_t_18]] - `references` [EXTRACTED]
- [[upper_ok_2]] - `defines` [EXTRACTED]
- [[winner]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Diagnostics_Test_Helpers
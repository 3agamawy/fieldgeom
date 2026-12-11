---
source_file: "src/eval/reference.cpp"
type: "code"
community: "Community 51"
location: "L39"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_51
---

# Slot

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[reference.cpp]] · [src/eval/reference.cpp:39](vscode://file/C:/Users/3agamawy/fieldgeom/src/eval/reference.cpp:39)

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
- [[f_3]] - `defines` [EXTRACTED]
- [[farther()]] - `references` [EXTRACTED]
- [[flipped_1]] - `defines` [EXTRACTED]
- [[lower_ok_2]] - `defines` [EXTRACTED]
- [[max_of()_1]] - `references` [EXTRACTED]
- [[min_of()_1]] - `references` [EXTRACTED]
- [[neg_of()]] - `references` [EXTRACTED]
- [[offset_of()]] - `references` [EXTRACTED]
- [[reference.cpp]] - `contains` [EXTRACTED]
- [[run()_7]] - `references` [EXTRACTED]
- [[took_b]] - `defines` [EXTRACTED]
- [[uint32_t_63]] - `references` [EXTRACTED]
- [[upper_ok_2]] - `defines` [EXTRACTED]
- [[winner]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_51
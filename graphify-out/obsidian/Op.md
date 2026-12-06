---
source_file: "include/fieldgeom/compile/program.h"
type: "code"
community: "Expected Shell Data"
location: "L67"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Expected_Shell_Data
---

# Op

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::compile::Op` · in [[program.h]] · [include/fieldgeom/compile/program.h:67](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/compile/program.h:67)

```cpp
// Operands a and b are the positions of earlier instructions, except for Leaf, where a is the
// position of the leaf. Offset subtracts c, which is the node's distance in world millimetres
// (an interval, because a scale above the node multiplies it).
enum class Op : std::uint8_t { Leaf, Min, Max, Neg, Offset, MinRange, MaxRange };
```
<!-- context:end -->

## Connections
- [[dot-emit()]] - `references` [EXTRACTED]
- [[Instr]] - `references` [EXTRACTED]
- [[Leaf_3]] - `case_of` [EXTRACTED]
- [[Max_2]] - `case_of` [EXTRACTED]
- [[MaxRange]] - `case_of` [EXTRACTED]
- [[Min_2]] - `case_of` [EXTRACTED]
- [[MinRange]] - `case_of` [EXTRACTED]
- [[Neg]] - `case_of` [EXTRACTED]
- [[Offset_1]] - `case_of` [EXTRACTED]
- [[ops()]] - `references` [EXTRACTED]
- [[program.h]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Expected_Shell_Data
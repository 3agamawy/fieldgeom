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

# MaxRange

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[program.h]] · [include/fieldgeom/compile/program.h:67](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/compile/program.h:67)

```cpp
// Operands a and b are the positions of earlier instructions, except for Leaf, where a is the
// position of the leaf. Offset subtracts c, which is the node's distance in world millimetres
// (an interval, because a scale above the node multiplies it).
enum class Op : std::uint8_t { Leaf, Min, Max, Neg, Offset, MinRange, MaxRange };
```
<!-- context:end -->

## Connections
- [[Op]] - `case_of` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Expected_Shell_Data
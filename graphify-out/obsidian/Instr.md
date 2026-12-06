---
source_file: "include/fieldgeom/compile/program.h"
type: "code"
community: "Expected Shell Data"
location: "L68"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Expected_Shell_Data
---

# Instr

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::compile::Instr` · in [[program.h]] · [include/fieldgeom/compile/program.h:68](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/compile/program.h:68)

```cpp
struct Instr {
  Op op = Op::Leaf;
  std::uint32_t a = 0;
  std::uint32_t b = 0;
  Interval c{0.0};
};
```
<!-- context:end -->

## Connections
- [[Interval]] - `references` [EXTRACTED]
- [[Op]] - `references` [EXTRACTED]
- [[Program]] - `references` [EXTRACTED]
- [[a_4]] - `defines` [EXTRACTED]
- [[b_3]] - `defines` [EXTRACTED]
- [[c_2]] - `defines` [EXTRACTED]
- [[op_1]] - `defines` [EXTRACTED]
- [[program.h]] - `contains` [EXTRACTED]
- [[uint32_t_36]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Expected_Shell_Data
---
source_file: "include/fieldgeom/compile/program.h"
type: "code"
community: "Community 247"
location: "L96"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_247
---

# Instr

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::compile::Instr` · in [[program.h]] · [include/fieldgeom/compile/program.h:96](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/compile/program.h:96)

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
- [[Op_1]] - `references` [EXTRACTED]
- [[Program]] - `references` [EXTRACTED]
- [[Tape]] - `references` [EXTRACTED]
- [[a_4]] - `defines` [EXTRACTED]
- [[b_4]] - `defines` [EXTRACTED]
- [[c_3]] - `defines` [EXTRACTED]
- [[op_6]] - `defines` [EXTRACTED]
- [[program.h]] - `contains` [EXTRACTED]
- [[uint32_t_18]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_247
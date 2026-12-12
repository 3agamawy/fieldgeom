---
source_file: "src/process/stock.cpp"
type: "code"
community: "Community 146"
location: "L144"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_146
---

# Stock::field()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::process::Stock::field` · in [[stock.cpp]] · [src/process/stock.cpp:144](vscode://file/C:/Users/3agamawy/fieldgeom/src/process/stock.cpp:144)

```cpp
FramedField Stock::field(std::uint64_t state) const {
  return {Frames::machine(), program(state).program};
}
```
<!-- context:end -->

## Connections
- [[dot-machine()]] - `calls` [EXTRACTED]
- [[dot-program()]] - `calls` [EXTRACTED]
- [[FramedField]] - `references` [EXTRACTED]
- [[Stock]] - `method` [EXTRACTED]
- [[stock.cpp]] - `contains` [EXTRACTED]
- [[uint64_t_70]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_146
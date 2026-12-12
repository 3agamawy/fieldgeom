---
source_file: "src/sweep/sweep.cpp"
type: "code"
community: "Community 40"
location: "L237"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_40
---

# linear_move_sweep()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[sweep.cpp]] · [src/sweep/sweep.cpp:237](vscode://file/C:/Users/3agamawy/fieldgeom/src/sweep/sweep.cpp:237)

```cpp
const SweepMethod& linear_move_sweep() {
  static const LinearMoveSweep method;
  return method;
}
```
<!-- context:end -->

## Connections
- [[SweepMethod]] - `references` [EXTRACTED]
- [[Sweptplain()]] - `calls` [EXTRACTED]
- [[sweep.cpp]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_40
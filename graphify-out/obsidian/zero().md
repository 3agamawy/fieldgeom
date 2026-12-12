---
source_file: "src/sweep/sweep.cpp"
type: "code"
community: "Community 4"
location: "L20"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_4
---

# zero()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[sweep.cpp]] · [src/sweep/sweep.cpp:20](vscode://file/C:/Users/3agamawy/fieldgeom/src/sweep/sweep.cpp:20)

```cpp
bool zero(const Interval& a) { return a.lo() == 0.0 && a.hi() == 0.0; }
```
<!-- context:end -->

## Connections
- [[dot-eval()_10]] - `calls` [EXTRACTED]
- [[dot-hi()]] - `calls` [INFERRED]
- [[dot-lo()]] - `calls` [INFERRED]
- [[dot-range()_9]] - `calls` [EXTRACTED]
- [[Interval]] - `references` [EXTRACTED]
- [[level()]] - `calls` [EXTRACTED]
- [[sweep.cpp]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_4
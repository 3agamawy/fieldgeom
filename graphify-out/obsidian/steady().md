---
source_file: "src/eval/budget.cpp"
type: "code"
community: "Community 201"
location: "L13"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_201
---

# steady()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[budget.cpp]] · [src/eval/budget.cpp:13](vscode://file/C:/Users/3agamawy/fieldgeom/src/eval/budget.cpp:13)

```cpp
double steady() {
  return std::chrono::duration<double>(std::chrono::steady_clock::now().time_since_epoch()).count();
}
```
<!-- context:end -->

## Connections
- [[budget.cpp]] - `contains` [EXTRACTED]
- [[evaluate_within()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_201
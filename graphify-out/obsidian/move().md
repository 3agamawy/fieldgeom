---
source_file: "tests/edit_test.cpp"
type: "code"
community: "Community 173"
location: "L73"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_173
---

# move()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[edit_test.cpp]] · [tests/edit_test.cpp:73](vscode://file/C:/Users/3agamawy/fieldgeom/tests/edit_test.cpp:73)

```cpp
RoundEdit move(double x, double y) {
  RoundEdit e;
  e.op = EditOp::Move;
  e.by = {x, y, 0.0};
  return e;
}
```
<!-- context:end -->

## Connections
- [[RoundEdit_3]] - `references` [EXTRACTED]
- [[TEST()_10]] - `calls` [EXTRACTED]
- [[edit_test.cpp]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_173
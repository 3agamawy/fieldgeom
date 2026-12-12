---
source_file: "tests/edit_test.cpp"
type: "code"
community: "Community 173"
location: "L67"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_173
---

# resize()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[edit_test.cpp]] · [tests/edit_test.cpp:67](vscode://file/C:/Users/3agamawy/fieldgeom/tests/edit_test.cpp:67)

```cpp
RoundEdit resize(double radius) {
  RoundEdit e;
  e.op = EditOp::Resize;
  e.radius = radius;
  return e;
}
```
<!-- context:end -->

## Connections
- [[RoundEdit_3]] - `references` [EXTRACTED]
- [[TEST()_10]] - `calls` [EXTRACTED]
- [[edit_test.cpp]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_173
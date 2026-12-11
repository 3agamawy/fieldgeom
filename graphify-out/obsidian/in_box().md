---
source_file: "tests/shell_test.cpp"
type: "code"
community: "Community 177"
location: "L204"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_177
---

# in_box()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[shell_test.cpp]] · [tests/shell_test.cpp:204](vscode://file/C:/Users/3agamawy/fieldgeom/tests/shell_test.cpp:204)

```cpp
bool in_box(double x, double y, double x0, double y0, double x1, double y1) {
  return x > x0 && x < x1 && y > y0 && y < y1;
}
```
<!-- context:end -->

## Connections
- [[TEST()_11]] - `calls` [EXTRACTED]
- [[shell_test.cpp]] - `contains` [EXTRACTED]
- [[touching()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_177
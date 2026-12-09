---
source_file: "tests/shell_test.cpp"
type: "code"
community: "Community 196"
location: "L207"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_196
---

# in_disc()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[shell_test.cpp]] · [tests/shell_test.cpp:207](vscode://file/C:/Users/3agamawy/fieldgeom/tests/shell_test.cpp:207)

```cpp
bool in_disc(double x, double y, double cx, double cy, double r) {
  return std::hypot(x - cx, y - cy) < r;
}
```
<!-- context:end -->

## Connections
- [[TEST()_10]] - `calls` [EXTRACTED]
- [[shell_test.cpp]] - `contains` [EXTRACTED]
- [[touching()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_196
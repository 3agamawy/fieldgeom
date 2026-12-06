---
source_file: "tests/eval_test.cpp"
type: "code"
community: "Diagnostic Severity"
location: "L57"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Diagnostic_Severity
---

# block_with_hole()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[eval_test.cpp]] · [tests/eval_test.cpp:57](vscode://file/C:/Users/3agamawy/fieldgeom/tests/eval_test.cpp:57)

```cpp
Block block_with_hole() {
  Block b;
  b.block = b.g.add(Kind::Box, {}, {40.0, 30.0, 12.0}, "block");
  b.hole = b.g.add(Kind::Cylinder, {}, {10.0, 20.0}, "hole");
  b.part = b.g.add(Kind::Difference, {b.block, b.hole}, {});
  return b;
}
```
<!-- context:end -->

## Connections
- [[Block]] - `references` [EXTRACTED]
- [[TEST()_12]] - `calls` [EXTRACTED]
- [[eval_test.cpp]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Diagnostic_Severity
---
source_file: "tests/shell_test.cpp"
type: "code"
community: "Community 177"
location: "L443"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_177
---

# turn()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[shell_test.cpp]] · [tests/shell_test.cpp:443](vscode://file/C:/Users/3agamawy/fieldgeom/tests/shell_test.cpp:443)

```cpp
void turn(Loop& loop) {
  std::reverse(loop.coedges.begin(), loop.coedges.end());
  for (CoEdge& ce : loop.coedges) {
    ce.reversed = !ce.reversed;
  }
}
```
<!-- context:end -->

## Connections
- [[Loop_3]] - `references` [EXTRACTED]
- [[TEST()_11]] - `calls` [EXTRACTED]
- [[shell_test.cpp]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_177
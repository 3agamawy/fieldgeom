---
source_file: "src/view/cells.cpp"
type: "code"
community: "Community 246"
location: "L25"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_246
---

# touches_any()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[cells.cpp]] · [src/view/cells.cpp:25](vscode://file/C:/Users/3agamawy/fieldgeom/src/view/cells.cpp:25)

```cpp
bool touches_any(const Box3& box, std::span<const Box3> boxes) {
  for (const Box3& b : boxes) {
    if (touch(box, b)) return true;
  }
  return false;
}
```
<!-- context:end -->

## Connections
- [[Box3]] - `references` [EXTRACTED]
- [[cells.cpp]] - `contains` [EXTRACTED]
- [[descend()]] - `calls` [EXTRACTED]
- [[refill()_1]] - `calls` [EXTRACTED]
- [[span_23]] - `references` [EXTRACTED]
- [[touch()_1]] - `calls` [INFERRED]

#graphify/code #graphify/EXTRACTED #community/Community_246
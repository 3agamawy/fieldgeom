---
source_file: "tests/seam_free_test.cpp"
type: "code"
community: "Community 57"
location: "L174"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_57
---

# same_face()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[seam_free_test.cpp]] · [tests/seam_free_test.cpp:174](vscode://file/C:/Users/3agamawy/fieldgeom/tests/seam_free_test.cpp:174)

```cpp
bool same_face(const fg::PatchId& a, const fg::PatchId& b) {
  return a.role() == b.role() && a.node() == b.node() && a.face() == b.face();
}
```
<!-- context:end -->

## Connections
- [[dot-face()_5]] - `calls` [INFERRED]
- [[dot-node()_1]] - `calls` [INFERRED]
- [[dot-role()_1]] - `calls` [INFERRED]
- [[PatchId]] - `references` [EXTRACTED]
- [[TEST()_27]] - `calls` [EXTRACTED]
- [[seam_free_test.cpp]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_57
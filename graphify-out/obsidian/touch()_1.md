---
source_file: "src/feature/edit.cpp"
type: "code"
community: "Community 246"
location: "L161"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_246
---

# touch()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[edit.cpp]] · [src/feature/edit.cpp:161](vscode://file/C:/Users/3agamawy/fieldgeom/src/feature/edit.cpp:161)

```cpp
void touch(std::vector<PatchId>& touched, const PatchId& p) {
  if (p.none()) return;
  for (const PatchId& t : touched) {
    if (t.bits == p.bits) return;
  }
  touched.push_back(p);
}
```
<!-- context:end -->

## Connections
- [[dot-none()]] - `calls` [INFERRED]
- [[PatchId]] - `references` [EXTRACTED]
- [[descend()]] - `calls` [INFERRED]
- [[edit.cpp]] - `contains` [EXTRACTED]
- [[refill()_1]] - `calls` [INFERRED]
- [[status()]] - `calls` [EXTRACTED]
- [[touches_any()]] - `calls` [INFERRED]
- [[vector_45]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_246
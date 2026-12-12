---
source_file: "src/api/checks.cpp"
type: "code"
community: "Community 390"
location: "L40"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_390
---

# add()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[apichecks.cpp]] · [src/api/checks.cpp:40](vscode://file/C:/Users/3agamawy/fieldgeom/src/api/checks.cpp:40)

```cpp
void add(std::vector<PatchId>& out, const PatchId& p) {
  if (!p.none()) out.push_back(p);
}
```
<!-- context:end -->

## Connections
- [[dot-none()]] - `calls` [INFERRED]
- [[PatchId]] - `references` [EXTRACTED]
- [[apichecks.cpp]] - `contains` [EXTRACTED]
- [[faces_of()_1]] - `calls` [EXTRACTED]
- [[vector_114]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_390
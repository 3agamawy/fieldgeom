---
source_file: "src/view/witness.cpp"
type: "code"
community: "Community 246"
location: "L326"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_246
---

# usable()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[witness.cpp]] · [src/view/witness.cpp:326](vscode://file/C:/Users/3agamawy/fieldgeom/src/view/witness.cpp:326)

```cpp
bool usable(const eval::Sample& s) {
  return s.status != eval::Status::Unknown && std::isfinite(s.value) && norm(s.gradient) > 0.5;
}
```
<!-- context:end -->

## Connections
- [[Sample_26]] - `references` [EXTRACTED]
- [[find_ends()]] - `calls` [EXTRACTED]
- [[norm()_3]] - `calls` [INFERRED]
- [[witness.cpp]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_246
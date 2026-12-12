---
source_file: "src/view/direct.cpp"
type: "code"
community: "Community 211"
location: "L130"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_211
---

# no_bound()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[direct.cpp]] · [src/view/direct.cpp:130](vscode://file/C:/Users/3agamawy/fieldgeom/src/view/direct.cpp:130)

```cpp
bool no_bound(const eval::Sample& s) {
  return s.status == eval::Status::Unknown && !std::isfinite(s.error_bound);
}
```
<!-- context:end -->

## Connections
- [[Sample_19]] - `references` [EXTRACTED]
- [[direct.cpp]] - `contains` [EXTRACTED]
- [[direct_view()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_211
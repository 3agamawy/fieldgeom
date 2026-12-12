---
source_file: "src/api/checks.cpp"
type: "code"
community: "Community 423"
location: "L162"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_423
---

# to_string()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[apichecks.cpp]] · [src/api/checks.cpp:162](vscode://file/C:/Users/3agamawy/fieldgeom/src/api/checks.cpp:162)

```cpp
// --------------------------------------------------------------------------------------- dfm
const char* to_string(DfmCheck c) noexcept {
  switch (c) {
    case DfmCheck::Walls:
      return "walls";
    case DfmCheck::Corners:
      return "corners";
    case DfmCheck::Reach:
      return "reach";
    case DfmCheck::Clearance:
      return "clearance";
  }
  return "walls";
}
```
<!-- context:end -->

## Connections
- [[DfmCheck]] - `references` [EXTRACTED]
- [[apichecks.cpp]] - `contains` [EXTRACTED]
- [[dfm_check()]] - `calls` [EXTRACTED]
- [[write_json()_2]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_423
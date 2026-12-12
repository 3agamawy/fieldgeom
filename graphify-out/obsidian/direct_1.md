---
source_file: "apps/service/service.cpp"
type: "code"
community: "Community 171"
location: "L159"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_171
---

# direct

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[service.cpp]] · [apps/service/service.cpp:159](vscode://file/C:/Users/3agamawy/fieldgeom/apps/service/service.cpp:159)

```cpp
  std::unique_ptr<api::EvalJob> eval;        // a cut
  std::unique_ptr<api::ScanJob> scan;        // a map: a scan against the part
  std::unique_ptr<api::DirectJob> direct;    // a picture straight from the field (plan A)
```
<!-- context:end -->

## Connections
- [[Work]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_171
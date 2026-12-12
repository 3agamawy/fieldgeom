---
source_file: "apps/service/service.cpp"
type: "code"
community: "Community 171"
location: "L165"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_171
---

# made_on

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[service.cpp]] · [apps/service/service.cpp:165](vscode://file/C:/Users/3agamawy/fieldgeom/apps/service/service.cpp:165)

```cpp
  // The state of the model's document the job was started on, and that scene. A result whose
  // number is not the document's is stale: "dirty, re-check needed" (docs/DECISIONS.md, U50).
  std::uint64_t made_on = 0;
```
<!-- context:end -->

## Connections
- [[Work]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_171
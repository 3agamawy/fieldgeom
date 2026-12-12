---
source_file: "apps/fg/checks.cpp"
type: "code"
community: "Community 392"
location: "L122"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_392
---

# found()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[fgchecks.cpp]] · [apps/fg/checks.cpp:122](vscode://file/C:/Users/3agamawy/fieldgeom/apps/fg/checks.cpp:122)

```cpp
// True: the check found what it looks for.
bool found(const api::DfmReport& r) {
  switch (r.check) {
    case api::DfmCheck::Clearance:
      return r.clearance.relation != dfm::Relation::Apart;
    case api::DfmCheck::Walls:
      return !r.walls.thin.empty();
    case api::DfmCheck::Corners:
      return r.corners.refused != 0;
    case api::DfmCheck::Reach:
      return r.reach.unreached != 0;
  }
  return false;
}
```
<!-- context:end -->

## Connections
- [[DfmReport]] - `references` [EXTRACTED]
- [[dfm()_1]] - `calls` [EXTRACTED]
- [[fgchecks.cpp]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_392
---
source_file: "include/fieldgeom/sweep/profile.h"
type: "code"
community: "Community 4"
location: "L37"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_4
---

# Profile

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::sweep::Profile` · in [[profile.h]] · [include/fieldgeom/sweep/profile.h:37](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/sweep/profile.h:37)

```cpp
// The stages of one tool, the lowest first. Its solid is their union.
struct Profile {
  std::vector<Stage> stages;
  friend bool operator==(const Profile&, const Profile&) = default;
};
```
<!-- context:end -->

## Connections
- [[Stage]] - `references` [EXTRACTED]
- [[profile.h]] - `contains` [EXTRACTED]
- [[stages]] - `defines` [EXTRACTED]
- [[vector_125]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_4
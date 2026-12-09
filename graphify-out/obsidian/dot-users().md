---
source_file: "src/boundary/table.cpp"
type: "code"
community: "Community 20"
location: "L249"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_20
---

# .users()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[table.cpp]] · [src/boundary/table.cpp:249](vscode://file/C:/Users/3agamawy/fieldgeom/src/boundary/table.cpp:249)

```cpp
  void users() {
    users_.resize(carriers_.size());
    for (std::uint32_t i = 0; i < pieces_.size(); ++i) {
      for (const std::vector<Side>& group : pieces_[i].any) {
        for (const Side& s : group) {
          if (users_[s.carrier].empty() || users_[s.carrier].back() != i) {
            users_[s.carrier].push_back(i);
          }
        }
      }
    }
  }
```
<!-- context:end -->

## Connections
- [[dot-run()_3]] - `calls` [EXTRACTED]
- [[Builder_1]] - `method` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_20
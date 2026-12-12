---
source_file: "include/fieldgeom/feature/edit.h"
type: "code"
community: "Community 141"
location: "L101"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_141
---

# RoundStatus

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::feature::RoundStatus` · in [[edit.h]] · [include/fieldgeom/feature/edit.h:101](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/feature/edit.h:101)

```cpp
struct RoundStatus {
  EditState state = EditState::Ok;
  std::string reason;            // empty for ok
  std::vector<PatchId> touched;  // ambiguous: the faces the edit reaches, sorted by their bits
  std::uint32_t places = 0;      // places looked at on the new wall
  std::uint32_t shown = 0;       // of them, on the part and named as the edit's own face
  std::uint32_t bound_only = 0;  // of the answers, those that are a bound only
  std::uint64_t asked = 0;
  friend bool operator==(const RoundStatus&, const RoundStatus&) = default;
};
```
<!-- context:end -->

## Connections
- [[EditState]] - `references` [EXTRACTED]
- [[PatchId]] - `references` [EXTRACTED]
- [[RoundEntry]] - `references` [EXTRACTED]
- [[asked_3]] - `defines` [EXTRACTED]
- [[bound_only]] - `defines` [EXTRACTED]
- [[edit.h]] - `contains` [EXTRACTED]
- [[places]] - `defines` [EXTRACTED]
- [[reason_1]] - `defines` [EXTRACTED]
- [[shown_1]] - `defines` [EXTRACTED]
- [[state_7]] - `defines` [EXTRACTED]
- [[status()]] - `references` [EXTRACTED]
- [[string_21]] - `references` [EXTRACTED]
- [[touched]] - `defines` [EXTRACTED]
- [[uint32_t_17]] - `references` [EXTRACTED]
- [[uint64_t_12]] - `references` [EXTRACTED]
- [[vector_20]] - `references` [EXTRACTED]
- [[write_json()]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_141
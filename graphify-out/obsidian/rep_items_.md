---
source_file: "src/step/reader_impl.h"
type: "code"
community: "Reader Core"
location: "L241"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Reader_Core
---

# rep_items_

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[reader_impl.h]] · [src/step/reader_impl.h:241](vscode://file/C:/Users/3agamawy/fieldgeom/src/step/reader_impl.h:241)

```cpp
  std::vector<std::uint32_t> component_group_;  // per component: its group, or kNoGroup
  std::unordered_map<Inst, std::unordered_set<Inst>> rep_items_;
```
<!-- context:end -->

## Connections
- [[Reader]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Reader_Core
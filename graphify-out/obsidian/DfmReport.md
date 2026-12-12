---
source_file: "include/fieldgeom/api/checks.h"
type: "code"
community: "Community 392"
location: "L75"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_392
---

# DfmReport

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::api::DfmReport` · in [[checks.h]] · [include/fieldgeom/api/checks.h:75](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/api/checks.h:75)

```cpp
struct DfmReport {
  DfmCheck check = DfmCheck::Walls;
  dfm::Walls walls;
  dfm::Corners corners;
  dfm::Reach reach;
  dfm::Clearance clearance;
  double spacing = 0.0;  // the one that was used
  std::string note;      // no answer: why
};
```
<!-- context:end -->

## Connections
- [[Clearance_3]] - `references` [EXTRACTED]
- [[Corners_5]] - `references` [EXTRACTED]
- [[DfmCheck]] - `references` [EXTRACTED]
- [[DfmJobImpl]] - `references` [EXTRACTED]
- [[DfmJobreport()]] - `references` [EXTRACTED]
- [[Reach_10]] - `references` [EXTRACTED]
- [[Walls_3]] - `references` [EXTRACTED]
- [[check_4]] - `defines` [EXTRACTED]
- [[checks.h]] - `contains` [EXTRACTED]
- [[clearance_2]] - `defines` [EXTRACTED]
- [[corners_6]] - `defines` [EXTRACTED]
- [[dfm()]] - `references` [EXTRACTED]
- [[faces_of()_1]] - `references` [EXTRACTED]
- [[found()]] - `references` [EXTRACTED]
- [[note_8]] - `defines` [EXTRACTED]
- [[reach_9]] - `defines` [EXTRACTED]
- [[spacing_3]] - `defines` [EXTRACTED]
- [[string_106]] - `references` [EXTRACTED]
- [[walls_2]] - `defines` [EXTRACTED]
- [[write_json()_2]] - `references` [EXTRACTED]
- [[write_text()_1]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_392
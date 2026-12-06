---
source_file: "include/fieldgeom/api/engine.h"
type: "code"
community: "Job Progress"
location: "L30"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Job_Progress
---

# JobState

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::api::JobState` · in [[engine.h]] · [include/fieldgeom/api/engine.h:30](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/api/engine.h:30)

```cpp
enum class JobState : std::uint8_t { Queued, Running, Succeeded, Failed, Cancelled };
```
<!-- context:end -->

## Connections
- [[dot-finish()_2]] - `references` [EXTRACTED]
- [[Cancelled_3]] - `case_of` [EXTRACTED]
- [[Failed_1]] - `case_of` [EXTRACTED]
- [[ImportJobwait()]] - `references` [EXTRACTED]
- [[JobProgress]] - `references` [EXTRACTED]
- [[Queued]] - `case_of` [EXTRACTED]
- [[Running]] - `case_of` [EXTRACTED]
- [[Succeeded]] - `case_of` [EXTRACTED]
- [[engine.h]] - `contains` [EXTRACTED]
- [[to_string()_3]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Job_Progress
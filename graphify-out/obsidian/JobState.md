---
source_file: "include/fieldgeom/api/engine.h"
type: "code"
community: "Community 54"
location: "L111"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_54
---

# JobState

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::api::JobState` · in [[engine.h]] · [include/fieldgeom/api/engine.h:111](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/api/engine.h:111)

```cpp
enum class JobState : std::uint8_t { Queued, Running, Succeeded, Failed, Cancelled };
```
<!-- context:end -->

## Connections
- [[dot-end()_1]] - `references` [EXTRACTED]
- [[dot-finish()_4]] - `references` [EXTRACTED]
- [[dot-read()_4]] - `references` [EXTRACTED]
- [[dot-run()_9]] - `references` [EXTRACTED]
- [[dot-run()_10]] - `references` [EXTRACTED]
- [[dot-run()_11]] - `references` [EXTRACTED]
- [[dot-run()_12]] - `references` [EXTRACTED]
- [[dot-run()_13]] - `references` [EXTRACTED]
- [[dot-run()_14]] - `references` [EXTRACTED]
- [[dot-run()_15]] - `references` [EXTRACTED]
- [[Cancelled_3]] - `case_of` [EXTRACTED]
- [[Failed_3]] - `case_of` [EXTRACTED]
- [[Jobwait()]] - `references` [EXTRACTED]
- [[JobProgress]] - `references` [EXTRACTED]
- [[Queued]] - `case_of` [EXTRACTED]
- [[Running]] - `case_of` [EXTRACTED]
- [[Succeeded]] - `case_of` [EXTRACTED]
- [[engine.h]] - `contains` [EXTRACTED]
- [[to_string()_10]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_54
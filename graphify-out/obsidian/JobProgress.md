---
source_file: "include/fieldgeom/api/engine.h"
type: "code"
community: "Community 54"
location: "L114"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_54
---

# JobProgress

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::api::JobProgress` · in [[engine.h]] · [include/fieldgeom/api/engine.h:114](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/api/engine.h:114)

```cpp
struct JobProgress {
  JobState state = JobState::Queued;
  std::string stage;      // the current step in a few words
  double fraction = 0.0;  // the share of the job that is done, from 0 to 1
};
```
<!-- context:end -->

## Connections
- [[JobCore]] - `references` [EXTRACTED]
- [[Jobprogress()]] - `references` [EXTRACTED]
- [[JobState]] - `references` [EXTRACTED]
- [[Jobs anything longer than a frame runs as a cancellable job with progress; JobContext lives in core]] - `implements` [EXTRACTED]
- [[engine.h]] - `contains` [EXTRACTED]
- [[fraction]] - `defines` [EXTRACTED]
- [[stage_3]] - `defines` [EXTRACTED]
- [[state_16]] - `defines` [EXTRACTED]
- [[string_120]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_54
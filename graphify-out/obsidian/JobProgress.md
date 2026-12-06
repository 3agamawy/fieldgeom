---
source_file: "include/fieldgeom/api/engine.h"
type: "code"
community: "Fixture Shell Emission"
location: "L42"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Fixture_Shell_Emission
---

# JobProgress

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::api::JobProgress` · in [[engine.h]] · [include/fieldgeom/api/engine.h:42](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/api/engine.h:42)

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
- [[stage]] - `defines` [EXTRACTED]
- [[state_1]] - `defines` [EXTRACTED]
- [[string_34]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Fixture_Shell_Emission
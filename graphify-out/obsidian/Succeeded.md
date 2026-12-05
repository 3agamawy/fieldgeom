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

# Succeeded

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[engine.h]] · [include/fieldgeom/api/engine.h:30](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/api/engine.h:30)

```cpp
enum class JobState : std::uint8_t { Queued, Running, Succeeded, Failed, Cancelled };
```
<!-- context:end -->

## Connections
- [[JobState]] - `case_of` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Job_Progress
---
source_file: "include/fieldgeom/core/job.h"
type: "code"
community: "Community 150"
location: "L20"
tags:
  - graphify/code
  - graphify/INFERRED
  - community/Community_150
---

# .cancelled()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::JobContext::cancelled` · in [[job.h]] · [include/fieldgeom/core/job.h:20](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/core/job.h:20)

```cpp
  // True once the job has been asked to stop. Work must poll this and return early.
  virtual bool cancelled() const = 0;
```
<!-- context:end -->

## Connections
- [[dot-import()_2]] - `calls` [INFERRED]
- [[dot-prepare()]] - `calls` [INFERRED]
- [[dot-simulate()_1]] - `calls` [INFERRED]
- [[dot-stopped()]] - `calls` [INFERRED]
- [[JobContext]] - `method` [EXTRACTED]
- [[shape_scene()]] - `calls` [INFERRED]

#graphify/code #graphify/INFERRED #community/Community_150
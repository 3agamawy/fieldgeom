---
source_file: "include/fieldgeom/core/job.h"
type: "code"
community: "Community 211"
location: "L17"
tags:
  - graphify/code
  - graphify/INFERRED
  - community/Community_211
---

# .report()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::JobContext::report` · in [[job.h]] · [include/fieldgeom/core/job.h:17](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/core/job.h:17)

```cpp
  // `stage` names the current step in a few words. `fraction` is the share of the whole job that
  // is done, from 0 to 1. May be called often. Implementations must be cheap and thread-safe.
  virtual void report(std::string_view stage, double fraction) = 0;
```
<!-- context:end -->

## Connections
- [[dot-import()_2]] - `calls` [INFERRED]
- [[dot-prepare()]] - `calls` [INFERRED]
- [[dot-run()_2]] - `calls` [INFERRED]
- [[dot-simulate()_1]] - `calls` [INFERRED]
- [[JobContext]] - `method` [EXTRACTED]
- [[clearance()]] - `calls` [INFERRED]
- [[descend()]] - `calls` [INFERRED]
- [[direct_view()]] - `calls` [INFERRED]
- [[export_mesh()]] - `calls` [INFERRED]
- [[shape_scene()]] - `calls` [INFERRED]

#graphify/code #graphify/INFERRED #community/Community_211
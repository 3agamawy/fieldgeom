---
source_file: "src/core/job.cpp"
type: "code"
community: "Community 211"
location: "L13"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_211
---

# null_job_context()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[job.cpp]] · [src/core/job.cpp:13](vscode://file/C:/Users/3agamawy/fieldgeom/src/core/job.cpp:13)

```cpp
JobContext& null_job_context() noexcept {
  static NullJobContext context;
  return context;
}
```
<!-- context:end -->

## Connections
- [[JobContext]] - `references` [EXTRACTED]
- [[job.cpp]] - `contains` [EXTRACTED]
- [[mesh()]] - `calls` [INFERRED]
- [[wall_at()]] - `calls` [INFERRED]

#graphify/code #graphify/EXTRACTED #community/Community_211
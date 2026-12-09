---
source_file: "src/api/engine.cpp"
type: "code"
community: "Community 84"
location: "L309"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_84
---

# EvalJob::EvalJob()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::api::EvalJob::EvalJob` · in [[engine.cpp]] · [src/api/engine.cpp:309](vscode://file/C:/Users/3agamawy/fieldgeom/src/api/engine.cpp:309)

```cpp
EvalJob::EvalJob(std::unique_ptr<Impl> impl) : Job(std::move(impl)) {}
```
<!-- context:end -->

## Connections
- [[engine.cpp]] - `contains` [EXTRACTED]
- [[unique_ptr_18]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_84
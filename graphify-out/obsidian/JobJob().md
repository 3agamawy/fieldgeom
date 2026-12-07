---
source_file: "src/api/engine.cpp"
type: "code"
community: "Community 159"
location: "L120"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_159
---

# Job::Job()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[engine.cpp]] · [src/api/engine.cpp:120](vscode://file/C:/Users/3agamawy/fieldgeom/src/api/engine.cpp:120)

```cpp
Job::Job(std::unique_ptr<Core> core) : core_(std::move(core)) {}
```
<!-- context:end -->

## Connections
- [[dot-wait()]] - `calls` [INFERRED]
- [[cancel]] - `calls` [EXTRACTED]
- [[engine.cpp]] - `contains` [EXTRACTED]
- [[unique_ptr_4]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_159
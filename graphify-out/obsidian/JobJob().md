---
source_file: "src/api/engine.cpp"
type: "code"
community: "Community 249"
location: "L245"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_249
---

# Job::Job()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[engine.cpp]] · [src/api/engine.cpp:245](vscode://file/C:/Users/3agamawy/fieldgeom/src/api/engine.cpp:245)

```cpp
Job::Job(std::unique_ptr<Core> core) : core_(std::move(core)) {}
```
<!-- context:end -->

## Connections
- [[cancel]] - `calls` [EXTRACTED]
- [[engine.cpp]] - `contains` [EXTRACTED]
- [[unique_ptr_11]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_249
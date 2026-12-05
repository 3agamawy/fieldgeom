---
source_file: "src/api/engine.cpp"
type: "code"
community: "Import Job Internals"
location: "L40"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Import_Job_Internals
---

# .finish()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::api::ImportJob::Impl::finish` · in [[engine.cpp]] · [src/api/engine.cpp:40](vscode://file/C:/Users/3agamawy/fieldgeom/src/api/engine.cpp:40)

```cpp
  void finish(JobState state, std::string_view stage) {
    const std::lock_guard<std::mutex> lock(mutex);
    progress.state = state;
    progress.stage = stage;
    if (state == JobState::Succeeded) progress.fraction = 1.0;
  }
```
<!-- context:end -->

## Connections
- [[dot-run()_2]] - `calls` [EXTRACTED]
- [[Engineimport_file()]] - `calls` [EXTRACTED]
- [[ImportJobImpl]] - `method` [EXTRACTED]
- [[JobState]] - `references` [EXTRACTED]
- [[string_view_18]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Import_Job_Internals
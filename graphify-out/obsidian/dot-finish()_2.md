---
source_file: "src/api/engine.cpp"
type: "code"
community: "Fixture Shell Emission"
location: "L62"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Fixture_Shell_Emission
---

# .finish()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::api::Job::Core::finish` · in [[engine.cpp]] · [src/api/engine.cpp:62](vscode://file/C:/Users/3agamawy/fieldgeom/src/api/engine.cpp:62)

```cpp
  void finish(JobState state) {
    const std::lock_guard<std::mutex> lock(mutex);
    progress.state = state;
    progress.stage = state == JobState::Succeeded ? "done" : to_string(state);
    if (state == JobState::Succeeded) progress.fraction = 1.0;
  }
```
<!-- context:end -->

## Connections
- [[dot-fail()_3]] - `calls` [EXTRACTED]
- [[dot-start()]] - `calls` [EXTRACTED]
- [[JobCore]] - `method` [EXTRACTED]
- [[JobState]] - `references` [EXTRACTED]
- [[to_string()_2]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Fixture_Shell_Emission
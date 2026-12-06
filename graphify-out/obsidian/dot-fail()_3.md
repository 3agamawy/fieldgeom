---
source_file: "src/api/engine.cpp"
type: "code"
community: "Community 23"
location: "L70"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_23
---

# .fail()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::api::Job::Core::fail` · in [[engine.cpp]] · [src/api/engine.cpp:70](vscode://file/C:/Users/3agamawy/fieldgeom/src/api/engine.cpp:70)

```cpp
  // For a job that has failed before it started, so that the caller has one way to learn of
  // every failure.
  void fail(std::string why) {
    failure = std::move(why);
    finish(JobState::Failed);
  }
```
<!-- context:end -->

## Connections
- [[dot-finish()_2]] - `calls` [EXTRACTED]
- [[Engineimport_file()]] - `calls` [EXTRACTED]
- [[Engineload_file()]] - `calls` [EXTRACTED]
- [[JobCore]] - `method` [EXTRACTED]
- [[TEST()_16]] - `calls` [INFERRED]
- [[TEST()_7]] - `calls` [INFERRED]
- [[TEST()_15]] - `calls` [INFERRED]
- [[string_15]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_23
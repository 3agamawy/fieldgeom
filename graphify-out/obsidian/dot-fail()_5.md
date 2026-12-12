---
source_file: "src/api/engine.cpp"
type: "code"
community: "Community 54"
location: "L196"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_54
---

# .fail()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::api::Job::Core::fail` · in [[engine.cpp]] · [src/api/engine.cpp:196](vscode://file/C:/Users/3agamawy/fieldgeom/src/api/engine.cpp:196)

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
- [[dot-finish()_4]] - `calls` [EXTRACTED]
- [[JobCore]] - `method` [EXTRACTED]
- [[string_120]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_54
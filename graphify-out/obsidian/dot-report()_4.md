---
source_file: "src/api/engine.cpp"
type: "code"
community: "Fixture Shell Emission"
location: "L55"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Fixture_Shell_Emission
---

# .report()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::api::Job::Core::report` · in [[engine.cpp]] · [src/api/engine.cpp:55](vscode://file/C:/Users/3agamawy/fieldgeom/src/api/engine.cpp:55)

```cpp
  // What the running work sees.
  void report(std::string_view stage, double fraction) override {
    const std::lock_guard<std::mutex> lock(mutex);
    progress.stage = stage;
    progress.fraction = std::clamp(fraction, 0.0, 1.0);
  }
```
<!-- context:end -->

## Connections
- [[dot-run()_4]] - `calls` [EXTRACTED]
- [[JobCore]] - `method` [EXTRACTED]
- [[string_view_16]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Fixture_Shell_Emission
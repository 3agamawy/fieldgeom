---
source_file: "src/mesh/surface.cpp"
type: "code"
community: "Community 179"
location: "L855"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_179
---

# .begin()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[surface.cpp]] · [src/mesh/surface.cpp:855](vscode://file/C:/Users/3agamawy/fieldgeom/src/mesh/surface.cpp:855)

```cpp
  void begin(int step, const char* name) {
    step_ = step;
    name_ = name;
    sub_ = 0.0;
    asks_ = 0;
    say(0, 0);
  }
```
<!-- context:end -->

## Connections
- [[dot-run()_5]] - `calls` [EXTRACTED]
- [[dot-say()_1]] - `calls` [EXTRACTED]
- [[Builder]] - `method` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_179
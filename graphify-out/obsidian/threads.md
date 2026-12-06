---
source_file: "include/fieldgeom/api/engine.h"
type: "code"
community: "Fixture Shell Emission"
location: "L36"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Fixture_Shell_Emission
---

# threads

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[engine.h]] · [include/fieldgeom/api/engine.h:36](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/api/engine.h:36)

```cpp
  // Threads a batch of points is split over. No result depends on this number. The backend, the
  // memory limit and the seed arrive with their phases.
  unsigned threads = 1;
```
<!-- context:end -->

## Connections
- [[EngineConfig]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Fixture_Shell_Emission
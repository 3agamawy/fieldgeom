---
source_file: "include/fieldgeom/api/engine.h"
type: "code"
community: "Community 109"
location: "L42"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_109
---

# gpu

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[engine.h]] · [include/fieldgeom/api/engine.h:42](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/api/engine.h:42)

```cpp
  // Surfaces are drawn with the graphics card, and it answers points that may be a little off
  // (EvalOptions::within_mm). Without a card, or for a field it cannot take, the processor does it.
  bool gpu = false;
```
<!-- context:end -->

## Connections
- [[EngineConfig]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_109
---
source_file: "include/fieldgeom/mesh/surface.h"
type: "code"
community: "Community 152"
location: "L38"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_152
---

# on_round

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[surface.h]] · [include/fieldgeom/mesh/surface.h:38](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/mesh/surface.h:38)

```cpp
  // Given, it receives a picture after a round of a drawing that takes long enough to need one:
  // the first after `first_picture` seconds or more, the next ones at least `picture_every` apart.
  // The last round gives none: the finished surface follows. It does not depend on the pictures.
  std::function<void(Surface)> on_round;
```
<!-- context:end -->

## Connections
- [[SurfaceOptions]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_152
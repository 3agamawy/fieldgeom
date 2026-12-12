---
source_file: "include/fieldgeom/mesh/export.h"
type: "code"
community: "Community 328"
location: "L71"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_328
---

# asked

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[export.h]] · [include/fieldgeom/mesh/export.h:71](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/mesh/export.h:71)

```cpp
  std::uint64_t thin = 0;       // cells where two sheets of the surface pass
  std::uint64_t uncertain = 0;  // grid points whose sign the field could not prove
  std::uint64_t asked = 0;      // points the field was asked about
```
<!-- context:end -->

## Connections
- [[ExportMesh]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_328
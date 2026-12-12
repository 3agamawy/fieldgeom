---
source_file: "include/fieldgeom/brep/patch.h"
type: "code"
community: "Community 116"
location: "L52"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_116
---

# open

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[patch.h]] · [include/fieldgeom/brep/patch.h:52](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/brep/patch.h:52)

```cpp
  // Ends that are only there because a surface without an end was cut off: at the first and last u
  // and v, as bits 0 to 3. A face that reaches one of them is not bounded.
  std::uint8_t open = 0;
```
<!-- context:end -->

## Connections
- [[PatchSurface]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_116
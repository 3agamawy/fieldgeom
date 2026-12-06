---
source_file: "include/fieldgeom/brep/kernel.h"
type: "code"
community: "Diagnostic Record"
location: "L33"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Diagnostic_Record
---

# Sweep

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::brep::Sweep` · in [[kernel.h]] · [include/fieldgeom/brep/kernel.h:33](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/brep/kernel.h:33)

```cpp
// How much of a closed curve a stretch covers.
enum class Sweep : std::uint8_t { Minor, Half, Major, Full };  // less than half, half, more, all
```
<!-- context:end -->

## Connections
- [[Full]] - `case_of` [EXTRACTED]
- [[Half]] - `case_of` [EXTRACTED]
- [[Major_1]] - `case_of` [EXTRACTED]
- [[Minor_1]] - `case_of` [EXTRACTED]
- [[Stretch]] - `references` [EXTRACTED]
- [[kernel.h]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Diagnostic_Record
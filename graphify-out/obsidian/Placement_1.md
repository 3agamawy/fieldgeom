---
source_file: "src/step/reader_impl.h"
type: "code"
community: "Placement Result"
location: "L189"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Placement_Result
---

# Placement

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::step::Reader::Placement` · in [[reader_impl.h]] · [src/step/reader_impl.h:189](vscode://file/C:/Users/3agamawy/fieldgeom/src/step/reader_impl.h:189)

```cpp
  enum class Placement : std::uint8_t { Ok, Unsupported, Failed };  // the last two: reported
```
<!-- context:end -->

## Connections
- [[Failed]] - `case_of` [EXTRACTED]
- [[Ok]] - `case_of` [EXTRACTED]
- [[Reader]] - `contains` [EXTRACTED]
- [[Unsupported]] - `case_of` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Placement_Result
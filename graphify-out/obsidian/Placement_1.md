---
source_file: "src/step/reader_impl.h"
type: "code"
community: "Community 357"
location: "L200"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_357
---

# Placement

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::step::Reader::Placement` · in [[reader_impl.h]] · [src/step/reader_impl.h:200](vscode://file/C:/Users/3agamawy/fieldgeom/src/step/reader_impl.h:200)

```cpp
  enum class Placement : std::uint8_t { Ok, Unsupported, Failed };  // the last two: reported
```
<!-- context:end -->

## Connections
- [[Failed_2]] - `case_of` [EXTRACTED]
- [[Ok_5]] - `case_of` [EXTRACTED]
- [[Reader]] - `contains` [EXTRACTED]
- [[Unsupported_3]] - `case_of` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_357
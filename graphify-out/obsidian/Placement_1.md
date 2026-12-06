---
source_file: "src/step/reader_impl.h"
type: "code"
community: "Community 194"
location: "L189"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_194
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
- [[Unsupported_1]] - `case_of` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_194
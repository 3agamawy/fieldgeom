---
source_file: "src/step/reader_impl.h"
type: "code"
community: "Community 241"
location: "L190"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_241
---

# Placement

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::step::Reader::Placement` · in [[reader_impl.h]] · [src/step/reader_impl.h:190](vscode://file/C:/Users/3agamawy/fieldgeom/src/step/reader_impl.h:190)

```cpp
  enum class Placement : std::uint8_t { Ok, Unsupported, Failed };  // the last two: reported
```
<!-- context:end -->

## Connections
- [[Failed]] - `case_of` [EXTRACTED]
- [[Ok_2]] - `case_of` [EXTRACTED]
- [[Reader]] - `contains` [EXTRACTED]
- [[Unsupported_2]] - `case_of` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_241
---
source_file: "src/step/reader_impl.h"
type: "code"
community: "Community 197"
location: "L67"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_197
---

# State

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::step::Reader::State` · in [[reader_impl.h]] · [src/step/reader_impl.h:67](vscode://file/C:/Users/3agamawy/fieldgeom/src/step/reader_impl.h:67)

```cpp
  enum class State : std::uint8_t { Unseen, Used, Reported, Ignored };
```
<!-- context:end -->

## Connections
- [[Ignored_1]] - `case_of` [EXTRACTED]
- [[Reader]] - `defines` [EXTRACTED]
- [[Reported]] - `case_of` [EXTRACTED]
- [[Unseen]] - `case_of` [EXTRACTED]
- [[Used]] - `case_of` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_197
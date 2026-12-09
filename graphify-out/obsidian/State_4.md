---
source_file: "src/step/reader_impl.h"
type: "code"
community: "Community 296"
location: "L70"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_296
---

# State

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::step::Reader::State` · in [[reader_impl.h]] · [src/step/reader_impl.h:70](vscode://file/C:/Users/3agamawy/fieldgeom/src/step/reader_impl.h:70)

```cpp
  enum class State : std::uint8_t { Unseen, Used, Reported, Ignored };
```
<!-- context:end -->

## Connections
- [[Ignored_1]] - `case_of` [EXTRACTED]
- [[Reader]] - `defines` [EXTRACTED]
- [[Reported]] - `case_of` [EXTRACTED]
- [[Unseen]] - `case_of` [EXTRACTED]
- [[Used_3]] - `case_of` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_296
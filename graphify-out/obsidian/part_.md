---
source_file: "src/step/reader_impl.h"
type: "code"
community: "Community 13"
location: "L220"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_13
---

# part_

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[reader_impl.h]] · [src/step/reader_impl.h:220](vscode://file/C:/Users/3agamawy/fieldgeom/src/step/reader_impl.h:220)

```cpp
  // The part being built, and what was built for it already: per instance an index into the
  // model. `built_stamp_` says whether the entry belongs to the part and context in hand.
  io::Part* part_ = nullptr;
```
<!-- context:end -->

## Connections
- [[Reader]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_13
---
source_file: "src/step/reader_impl.h"
type: "code"
community: "Community 13"
location: "L226"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_13
---

# built_as_

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[reader_impl.h]] · [src/step/reader_impl.h:226](vscode://file/C:/Users/3agamawy/fieldgeom/src/step/reader_impl.h:226)

```cpp
  // What the entry was built as: 'v'ertex, 'e'dge, 'c'urve or 's'urface. A damaged file can use
  // one instance in two of these places, and an index into one list must never serve another.
  std::vector<char> built_as_;
```
<!-- context:end -->

## Connections
- [[Reader]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_13
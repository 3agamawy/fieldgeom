---
source_file: "src/step/reader_impl.h"
type: "code"
community: "Community 11"
location: "L254"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_11
---

# work_

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[reader_impl.h]] · [src/step/reader_impl.h:254](vscode://file/C:/Users/3agamawy/fieldgeom/src/step/reader_impl.h:254)

```cpp
  // A file can refer to one loop from a million faces. The work done for topology is limited to
  // what an honest file of the same size could ask for.
  std::uint64_t work_ = 0;
```
<!-- context:end -->

## Connections
- [[Reader]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_11
---
source_file: "include/fieldgeom/io/importer.h"
type: "code"
community: "Entity Census Entries"
location: "L91"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Entity_Census_Entries
---

# reported

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[importer.h]] · [include/fieldgeom/io/importer.h:91](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/io/importer.h:91)

```cpp
  std::uint64_t used = 0;      // read into the result
  std::uint64_t ignored = 0;   // left out by a stated rule
  std::uint64_t reported = 0;  // could not be used: covered by a diagnostic
```
<!-- context:end -->

## Connections
- [[CensusEntry]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Entity_Census_Entries
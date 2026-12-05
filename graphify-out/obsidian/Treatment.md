---
source_file: "include/fieldgeom/io/importer.h"
type: "code"
community: "Entity Census Entries"
location: "L80"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Entity_Census_Entries
---

# Treatment

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::io::Treatment` · in [[importer.h]] · [include/fieldgeom/io/importer.h:80](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/io/importer.h:80)

```cpp
enum class Treatment : std::uint8_t { Read, Ignored, Deferred, Unsupported, Unknown };
```
<!-- context:end -->

## Connections
- [[CensusEntry]] - `references` [EXTRACTED]
- [[Deferred]] - `case_of` [EXTRACTED]
- [[Ignored_2]] - `case_of` [EXTRACTED]
- [[Read]] - `case_of` [EXTRACTED]
- [[Unknown]] - `case_of` [EXTRACTED]
- [[Unsupported_3]] - `case_of` [EXTRACTED]
- [[importer.h]] - `contains` [EXTRACTED]
- [[to_string()]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Entity_Census_Entries
---
source_file: "include/fieldgeom/io/importer.h"
type: "code"
community: "Entity Census Entries"
location: "L88"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Entity_Census_Entries
---

# count

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[importer.h]] · [include/fieldgeom/io/importer.h:88](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/io/importer.h:88)

```cpp
  Treatment treatment = Treatment::Unknown;  // what the importer does with this type as a rule
  std::string kind;  // what the type is, in a few words: "tessellated geometry". May be empty
  std::uint64_t count = 0;
```
<!-- context:end -->

## Connections
- [[CensusEntry]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Entity_Census_Entries
---
source_file: "include/fieldgeom/io/importer.h"
type: "code"
community: "Entity Census Entries"
location: "L86"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Entity_Census_Entries
---

# treatment

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[importer.h]] · [include/fieldgeom/io/importer.h:86](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/io/importer.h:86)

```cpp
  std::string type;  // for an instance written with several type names: the names joined by '+'
  Treatment treatment = Treatment::Unknown;  // what the importer does with this type as a rule
```
<!-- context:end -->

## Connections
- [[CensusEntry]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Entity_Census_Entries
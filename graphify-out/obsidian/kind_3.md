---
source_file: "include/fieldgeom/io/importer.h"
type: "code"
community: "Entity Census Entries"
location: "L87"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Entity_Census_Entries
---

# kind

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[importer.h]] · [include/fieldgeom/io/importer.h:87](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/io/importer.h:87)

```cpp
  std::string type;  // for an instance written with several type names: the names joined by '+'
  Treatment treatment = Treatment::Unknown;  // what the importer does with this type as a rule
  std::string kind;  // what the type is, in a few words: "tessellated geometry". May be empty
```
<!-- context:end -->

## Connections
- [[CensusEntry]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Entity_Census_Entries
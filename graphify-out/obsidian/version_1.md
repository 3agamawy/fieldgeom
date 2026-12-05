---
source_file: "include/fieldgeom/io/importer.h"
type: "code"
community: "Importer Registry Tests"
location: "L132"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Importer_Registry_Tests
---

# version

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[importer.h]] · [include/fieldgeom/io/importer.h:132](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/io/importer.h:132)

```cpp
  std::string name;                     // "STEP"
  std::vector<std::string> extensions;  // lower case, without the dot
  std::string version;
```
<!-- context:end -->

## Connections
- [[ImporterInfo]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Importer_Registry_Tests
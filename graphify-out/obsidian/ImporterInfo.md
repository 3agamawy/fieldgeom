---
source_file: "include/fieldgeom/io/importer.h"
type: "code"
community: "Geometry Reader"
location: "L129"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Geometry_Reader
---

# ImporterInfo

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::io::ImporterInfo` · in [[importer.h]] · [include/fieldgeom/io/importer.h:129](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/io/importer.h:129)

```cpp
struct ImporterInfo {
  std::string name;                     // "STEP"
  std::vector<std::string> extensions;  // lower case, without the dot
  std::string version;
};
```
<!-- context:end -->

## Connections
- [[dot-info()_3]] - `references` [EXTRACTED]
- [[dot-info()_2]] - `references` [EXTRACTED]
- [[ImporterRegistrylist()]] - `references` [EXTRACTED]
- [[extensions]] - `defines` [EXTRACTED]
- [[importer.h]] - `contains` [EXTRACTED]
- [[name_21]] - `defines` [EXTRACTED]
- [[string_1]] - `references` [EXTRACTED]
- [[vector_36]] - `references` [EXTRACTED]
- [[version_1]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Geometry_Reader
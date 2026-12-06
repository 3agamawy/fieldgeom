---
source_file: "include/fieldgeom/io/importer.h"
type: "code"
community: "Inspect Report Writer"
location: "L102"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Inspect_Report_Writer
---

# preprocessor

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[importer.h]] · [include/fieldgeom/io/importer.h:102](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/io/importer.h:102)

```cpp
  std::string application_protocol;  // "AP203", "AP214", "AP242", or empty when not recognized
  std::string originating_system;    // as stated by the file, like the two below
  std::string preprocessor;
```
<!-- context:end -->

## Connections
- [[FileInfo]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Inspect_Report_Writer
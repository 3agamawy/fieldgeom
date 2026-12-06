---
source_file: "include/fieldgeom/io/importer.h"
type: "code"
community: "Inspect Report Writer"
location: "L101"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Inspect_Report_Writer
---

# originating_system

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[importer.h]] · [include/fieldgeom/io/importer.h:101](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/io/importer.h:101)

```cpp
  std::vector<std::string> schemas;  // as the file states them
  std::string application_protocol;  // "AP203", "AP214", "AP242", or empty when not recognized
  std::string originating_system;    // as stated by the file, like the two below
```
<!-- context:end -->

## Connections
- [[FileInfo]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Inspect_Report_Writer
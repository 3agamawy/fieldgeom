---
source_file: "include/fieldgeom/io/importer.h"
type: "code"
community: "Inspect Report Writer"
location: "L135"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Inspect_Report_Writer
---

# Probe

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::io::Probe` · in [[importer.h]] · [include/fieldgeom/io/importer.h:135](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/io/importer.h:135)

```cpp
struct Probe {
  bool recognized = false;
  std::string detail;  // for a recognized file: what it says it is
};
```
<!-- context:end -->

## Connections
- [[dot-probe()_2]] - `references` [EXTRACTED]
- [[dot-probe()_1]] - `references` [EXTRACTED]
- [[detail_1]] - `defines` [EXTRACTED]
- [[importer.h]] - `contains` [EXTRACTED]
- [[recognized]] - `defines` [EXTRACTED]
- [[string_25]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Inspect_Report_Writer
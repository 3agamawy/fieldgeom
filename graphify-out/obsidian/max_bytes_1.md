---
source_file: "include/fieldgeom/io/importer.h"
type: "code"
community: "Diagnostic Severity"
location: "L126"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Diagnostic_Severity
---

# max_bytes

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[importer.h]] · [include/fieldgeom/io/importer.h:126](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/io/importer.h:126)

```cpp
  std::uint64_t max_bytes = std::uint64_t{2} << 30;  // a larger file is refused
```
<!-- context:end -->

## Connections
- [[ImportOptions]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Diagnostic_Severity
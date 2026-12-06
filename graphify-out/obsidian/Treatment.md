---
source_file: "include/fieldgeom/io/importer.h"
type: "code"
community: "Diagnostic Severity"
location: "L80"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Diagnostic_Severity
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
- [[Deferred_1]] - `case_of` [EXTRACTED]
- [[Ignored_4]] - `case_of` [EXTRACTED]
- [[Read]] - `case_of` [EXTRACTED]
- [[Unknown_2]] - `case_of` [EXTRACTED]
- [[Unsupported_4]] - `case_of` [EXTRACTED]
- [[importer.h]] - `contains` [EXTRACTED]
- [[to_string()_3]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Diagnostic_Severity
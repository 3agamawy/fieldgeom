---
source_file: "include/fieldgeom/core/diagnostic.h"
type: "code"
community: "Diagnostic Record"
location: "L32"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Diagnostic_Record
---

# line

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[diagnostic.h]] · [include/fieldgeom/core/diagnostic.h:32](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/core/diagnostic.h:32)

```cpp
  std::uint64_t entity_id = 0;  // 0: not about one instance
  std::string entity_type;      // may be empty
  std::uint32_t line = 0;       // line in the file, from 1. 0: unknown
```
<!-- context:end -->

## Connections
- [[Diagnostic]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Diagnostic_Record
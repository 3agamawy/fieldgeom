---
source_file: "include/fieldgeom/core/diagnostic.h"
type: "code"
community: "Diagnostic Record"
location: "L31"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Diagnostic_Record
---

# entity_type

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[diagnostic.h]] · [include/fieldgeom/core/diagnostic.h:31](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/core/diagnostic.h:31)

```cpp
  std::string code;             // stable identifier, e.g. "step.syntax"
  std::uint64_t entity_id = 0;  // 0: not about one instance
  std::string entity_type;      // may be empty
```
<!-- context:end -->

## Connections
- [[Diagnostic]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Diagnostic_Record
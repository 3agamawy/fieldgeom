---
source_file: "include/fieldgeom/core/diagnostic.h"
type: "code"
community: "Community 84"
location: "L59"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_84
---

# CodeCount

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::Diagnostics::CodeCount` · in [[diagnostic.h]] · [include/fieldgeom/core/diagnostic.h:59](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/core/diagnostic.h:59)

```cpp
  struct CodeCount {
    std::string code;
    std::uint64_t total = 0;  // added
    std::uint64_t kept = 0;   // present in items()
  };
```
<!-- context:end -->

## Connections
- [[Diagnostics]] - `contains` [EXTRACTED]
- [[Diagnosticsby_code()]] - `references` [EXTRACTED]
- [[code_7]] - `defines` [EXTRACTED]
- [[kept_2]] - `defines` [EXTRACTED]
- [[string_104]] - `references` [EXTRACTED]
- [[total_2]] - `defines` [EXTRACTED]
- [[uint64_t_42]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_84
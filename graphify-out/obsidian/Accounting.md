---
source_file: "include/fieldgeom/io/importer.h"
type: "code"
community: "Diagnostic Severity"
location: "L108"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Diagnostic_Severity
---

# Accounting

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::io::Accounting` · in [[importer.h]] · [include/fieldgeom/io/importer.h:108](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/io/importer.h:108)

```cpp
// instances == used + ignored + reported, always.
struct Accounting {
  std::uint64_t instances = 0;
  std::uint64_t used = 0;
  std::uint64_t ignored = 0;
  std::uint64_t reported = 0;
};
```
<!-- context:end -->

## Connections
- [[ImportResult]] - `references` [EXTRACTED]
- [[P1.9 census, accounting, diagnostics]] - `implements` [INFERRED]
- [[S8 an importer cannot skip an entity silently used + ignored + reported must add up]] - `rationale_for` [INFERRED]
- [[ignored_2]] - `defines` [EXTRACTED]
- [[importer.h]] - `contains` [EXTRACTED]
- [[instances_3]] - `defines` [EXTRACTED]
- [[reported_1]] - `defines` [EXTRACTED]
- [[uint64_t_25]] - `references` [EXTRACTED]
- [[used_1]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Diagnostic_Severity
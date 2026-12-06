---
source_file: "include/fieldgeom/core/diagnostic.h"
type: "code"
community: "Expected Face Loops"
location: "L49"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Expected_Face_Loops
---

# .add_once()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::Diagnostics::add_once` · in [[diagnostic.h]] · [include/fieldgeom/core/diagnostic.h:49](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/core/diagnostic.h:49)

```cpp
  // Like add(), but only the first entry under a code is kept. Later ones are counted. For
  // findings that repeat without adding information, such as a spelling the reader tolerates.
  void add_once(Severity severity, std::string_view code, SourceRef where, std::uint32_t line,
                std::string message, std::string effect = {});
```
<!-- context:end -->

## Connections
- [[Diagnostics]] - `method` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Expected_Face_Loops
---
source_file: "include/fieldgeom/core/diagnostic.h"
type: "code"
community: "Diagnostics Counts"
location: "L56"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Diagnostics_Counts
---

# .total()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::Diagnostics::total` · in [[diagnostic.h]] · [include/fieldgeom/core/diagnostic.h:56](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/core/diagnostic.h:56)

```cpp
  // How many were added with this severity, kept or not.
  std::uint64_t total(Severity s) const noexcept { return totals_[static_cast<int>(s)]; }
```
<!-- context:end -->

## Connections
- [[dot-has_errors()]] - `calls` [EXTRACTED]
- [[Diagnostics]] - `method` [EXTRACTED]
- [[Severity]] - `references` [EXTRACTED]
- [[TEST()_1]] - `calls` [INFERRED]
- [[report_text()]] - `calls` [INFERRED]
- [[uint64_t_11]] - `references` [EXTRACTED]
- [[view()]] - `calls` [INFERRED]
- [[write_summary()]] - `calls` [INFERRED]

#graphify/code #graphify/EXTRACTED #community/Diagnostics_Counts
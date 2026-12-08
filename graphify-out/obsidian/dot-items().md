---
source_file: "include/fieldgeom/core/diagnostic.h"
type: "code"
community: "Community 145"
location: "L53"
tags:
  - graphify/code
  - graphify/INFERRED
  - community/Community_145
---

# .items()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::Diagnostics::items` · in [[diagnostic.h]] · [include/fieldgeom/core/diagnostic.h:53](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/core/diagnostic.h:53)

```cpp
  // The kept entries, in the order they were added.
  const std::vector<Diagnostic>& items() const noexcept { return items_; }
```
<!-- context:end -->

## Connections
- [[Diagnostic]] - `references` [EXTRACTED]
- [[Diagnostics]] - `method` [EXTRACTED]
- [[TEST()_18]] - `calls` [INFERRED]
- [[TEST()_6]] - `calls` [INFERRED]
- [[all_diagnostics()]] - `calls` [INFERRED]
- [[all_messages()]] - `calls` [INFERRED]
- [[ask_refused()]] - `calls` [INFERRED]
- [[codes()]] - `calls` [INFERRED]
- [[count_at()]] - `calls` [INFERRED]
- [[edited()]] - `calls` [INFERRED]
- [[expect_diagnostics()]] - `calls` [INFERRED]
- [[features()]] - `calls` [INFERRED]
- [[fingerprint()_1]] - `calls` [INFERRED]
- [[first()]] - `calls` [INFERRED]
- [[must()]] - `calls` [INFERRED]
- [[probe()_1]] - `calls` [INFERRED]
- [[report_text()]] - `calls` [INFERRED]
- [[vector_18]] - `references` [EXTRACTED]
- [[view()]] - `calls` [INFERRED]
- [[view_slices_json()]] - `calls` [INFERRED]
- [[write_diagnostics()]] - `calls` [INFERRED]

#graphify/code #graphify/INFERRED #community/Community_145
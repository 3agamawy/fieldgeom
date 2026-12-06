---
source_file: "include/fieldgeom/compile/program.h"
type: "code"
community: "Community 84"
location: "L118"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_84
---

# Compiled

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::compile::Compiled` · in [[program.h]] · [include/fieldgeom/compile/program.h:118](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/compile/program.h:118)

```cpp
struct Compiled {
  std::shared_ptr<const Program> program;  // null when there are errors
  std::vector<Diagnostic> diagnostics;
};
```
<!-- context:end -->

## Connections
- [[Diagnostic]] - `references` [EXTRACTED]
- [[Program]] - `references` [EXTRACTED]
- [[codes()]] - `references` [EXTRACTED]
- [[compile()]] - `references` [EXTRACTED]
- [[diagnostics_4]] - `defines` [EXTRACTED]
- [[program_4]] - `defines` [EXTRACTED]
- [[program.h]] - `contains` [EXTRACTED]
- [[shared_ptr_14]] - `references` [EXTRACTED]
- [[vector_59]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_84
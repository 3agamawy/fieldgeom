---
source_file: "include/fieldgeom/compile/program.h"
type: "code"
community: "Community 222"
location: "L161"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_222
---

# Compiled

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::compile::Compiled` · in [[program.h]] · [include/fieldgeom/compile/program.h:161](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/compile/program.h:161)

```cpp
struct Compiled {
  std::shared_ptr<const Program> program;  // null when there are errors
  std::vector<Diagnostic> diagnostics;
};
```
<!-- context:end -->

## Connections
- [[dot-program()]] - `references` [EXTRACTED]
- [[Diagnostic]] - `references` [EXTRACTED]
- [[Program]] - `references` [EXTRACTED]
- [[Stockprogram()]] - `references` [EXTRACTED]
- [[codes()]] - `references` [EXTRACTED]
- [[compile()]] - `references` [EXTRACTED]
- [[diagnostics_3]] - `defines` [EXTRACTED]
- [[program_5]] - `defines` [EXTRACTED]
- [[program.h]] - `contains` [EXTRACTED]
- [[shared_ptr_25]] - `references` [EXTRACTED]
- [[vector_66]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_222
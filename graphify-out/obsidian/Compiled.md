---
source_file: "include/fieldgeom/compile/program.h"
type: "code"
community: "Community 114"
location: "L132"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_114
---

# Compiled

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::compile::Compiled` · in [[program.h]] · [include/fieldgeom/compile/program.h:132](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/compile/program.h:132)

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
- [[codes()_1]] - `references` [EXTRACTED]
- [[compile()]] - `references` [EXTRACTED]
- [[diagnostics_1]] - `defines` [EXTRACTED]
- [[program_2]] - `defines` [EXTRACTED]
- [[program.h]] - `contains` [EXTRACTED]
- [[shared_ptr_2]] - `references` [EXTRACTED]
- [[vector_7]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_114
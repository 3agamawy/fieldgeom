---
source_file: "include/fieldgeom/compile/program.h"
type: "code"
community: "Community 51"
location: "L146"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_51
---

# Compiled

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::compile::Compiled` · in [[program.h]] · [include/fieldgeom/compile/program.h:146](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/compile/program.h:146)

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
- [[diagnostics_6]] - `defines` [EXTRACTED]
- [[program_15]] - `defines` [EXTRACTED]
- [[program.h]] - `contains` [EXTRACTED]
- [[shared_ptr_45]] - `references` [EXTRACTED]
- [[vector_130]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_51
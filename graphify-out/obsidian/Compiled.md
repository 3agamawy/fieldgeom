---
source_file: "include/fieldgeom/compile/program.h"
type: "code"
community: "Community 90"
location: "L145"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_90
---

# Compiled

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::compile::Compiled` · in [[program.h]] · [include/fieldgeom/compile/program.h:145](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/compile/program.h:145)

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
- [[codes()_2]] - `references` [EXTRACTED]
- [[compile()]] - `references` [EXTRACTED]
- [[diagnostics_6]] - `defines` [EXTRACTED]
- [[program_10]] - `defines` [EXTRACTED]
- [[program.h]] - `contains` [EXTRACTED]
- [[shared_ptr_38]] - `references` [EXTRACTED]
- [[vector_124]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_90
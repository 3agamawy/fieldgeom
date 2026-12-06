---
source_file: "include/fieldgeom/brep/model.h"
type: "code"
community: "Community 36"
location: "L136"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_36
---

# Shell

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::brep::Shell` · in [[brepmodel.h]] · [include/fieldgeom/brep/model.h:136](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/brep/model.h:136)

```cpp
struct Shell {
  std::vector<std::uint32_t> faces;
  bool closed = false;   // set by the topology check
  bool is_void = false;  // bounds a cavity inside the solid
  SourceRef source;
};
```
<!-- context:end -->

## Connections
- [[Readerface()]] - `references` [EXTRACTED]
- [[Readermissing_face()]] - `references` [EXTRACTED]
- [[Solid]] - `references` [EXTRACTED]
- [[SourceRef]] - `references` [EXTRACTED]
- [[brepmodel.h]] - `contains` [EXTRACTED]
- [[check_shell()]] - `references` [EXTRACTED]
- [[closed_1]] - `defines` [EXTRACTED]
- [[faces_7]] - `defines` [EXTRACTED]
- [[is_void_1]] - `defines` [EXTRACTED]
- [[source_7]] - `defines` [EXTRACTED]
- [[uint32_t_22]] - `references` [EXTRACTED]
- [[vector_34]] - `references` [EXTRACTED]
- [[write_shell()]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_36
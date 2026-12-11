---
source_file: "include/fieldgeom/brep/model.h"
type: "code"
community: "Community 9"
location: "L176"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_9
---

# Shell

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::brep::Shell` · in [[brepmodel.h]] · [include/fieldgeom/brep/model.h:176](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/brep/model.h:176)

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
- [[TEST()_12]] - `references` [EXTRACTED]
- [[any_same_way()]] - `references` [EXTRACTED]
- [[brepmodel.h]] - `contains` [EXTRACTED]
- [[check_shell()]] - `references` [EXTRACTED]
- [[closed_7]] - `defines` [EXTRACTED]
- [[faces_17]] - `defines` [EXTRACTED]
- [[is_void_1]] - `defines` [EXTRACTED]
- [[source_10]] - `defines` [EXTRACTED]
- [[turn_loops()]] - `references` [EXTRACTED]
- [[uint32_t_79]] - `references` [EXTRACTED]
- [[vector_120]] - `references` [EXTRACTED]
- [[write_shell()]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_9
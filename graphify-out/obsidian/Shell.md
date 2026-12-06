---
source_file: "include/fieldgeom/brep/model.h"
type: "code"
community: "B-rep Topology Types"
location: "L136"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/B-rep_Topology_Types
---

# Shell

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::brep::Shell` · in [[model.h]] · [include/fieldgeom/brep/model.h:136](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/brep/model.h:136)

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
- [[check_shell()]] - `references` [EXTRACTED]
- [[closed]] - `defines` [EXTRACTED]
- [[faces_2]] - `defines` [EXTRACTED]
- [[is_void]] - `defines` [EXTRACTED]
- [[model.h]] - `contains` [EXTRACTED]
- [[source_8]] - `defines` [EXTRACTED]
- [[uint32_t_11]] - `references` [EXTRACTED]
- [[vector_16]] - `references` [EXTRACTED]
- [[write_shell()]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/B-rep_Topology_Types
---
source_file: "include/fieldgeom/compile/program.h"
type: "code"
community: "Community 27"
location: "L130"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_27
---

# Resources

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[program.h]] · [include/fieldgeom/compile/program.h:130](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/compile/program.h:130)

```cpp
// Where the imported solids come from: the blob a FaceSet node names by its content hash.
using Resources = std::function<std::shared_ptr<const brep::FaceSet>(const graph::ResourceId&)>;
```
<!-- context:end -->

## Connections
- [[dot-Lowering()]] - `references` [EXTRACTED]
- [[Lowering]] - `references` [EXTRACTED]
- [[compile()]] - `references` [EXTRACTED]
- [[only()_1]] - `references` [EXTRACTED]
- [[program.h]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_27
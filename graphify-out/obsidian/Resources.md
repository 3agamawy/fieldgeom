---
source_file: "include/fieldgeom/compile/program.h"
type: "code"
community: "Community 172"
location: "L144"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_172
---

# Resources

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[program.h]] · [include/fieldgeom/compile/program.h:144](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/compile/program.h:144)

```cpp
// Where the imported solids come from: the blob a FaceSet node names by its content hash.
using Resources = std::function<std::shared_ptr<const brep::FaceSet>(const graph::ResourceId&)>;
```
<!-- context:end -->

## Connections
- [[dot-Lowering()]] - `references` [EXTRACTED]
- [[Lowering]] - `references` [EXTRACTED]
- [[compile()]] - `references` [EXTRACTED]
- [[local()]] - `references` [EXTRACTED]
- [[only()]] - `references` [EXTRACTED]
- [[program.h]] - `contains` [EXTRACTED]
- [[status()]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_172
---
source_file: "include/fieldgeom/compile/program.h"
type: "code"
community: "Community 336"
location: "L69"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_336
---

# source

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[program.h]] · [include/fieldgeom/compile/program.h:69](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/compile/program.h:69)

```cpp
  prim::Params params{};       // primitives: the sizes, in the leaf's own frame
  std::uint32_t resource = 0;  // FaceSet: index into Program::face_sets. Sweep: into sweeps
  graph::NodeId source;        // the node this leaf came from, for identity
```
<!-- context:end -->

## Connections
- [[Leaf]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_336
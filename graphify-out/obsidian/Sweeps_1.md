---
source_file: "include/fieldgeom/compile/program.h"
type: "code"
community: "Community 27"
location: "L159"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_27
---

# Sweeps

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[program.h]] · [include/fieldgeom/compile/program.h:159](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/compile/program.h:159)

```cpp
// The same for the swept solids that Sweep nodes name.
using Sweeps = std::function<std::shared_ptr<const sweep::Swept>(const graph::ResourceId&)>;
```
<!-- context:end -->

## Connections
- [[dot-Lowering()]] - `references` [EXTRACTED]
- [[Lowering]] - `references` [EXTRACTED]
- [[compile()]] - `references` [EXTRACTED]
- [[program.h]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_27
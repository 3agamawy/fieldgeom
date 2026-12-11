---
source_file: "src/mesh/elements.h"
type: "code"
community: "Community 103"
location: "L50"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_103
---

# .blob()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::mesh::Elements::blob` · in [[elements.h]] · [src/mesh/elements.h:50](vscode://file/C:/Users/3agamawy/fieldgeom/src/mesh/elements.h:50)

```cpp
  bool blob(std::uint32_t e) const { return list_[e].kind == Element::Kind::Blob; }
```
<!-- context:end -->

## Connections
- [[Elements]] - `method` [EXTRACTED]
- [[uint32_t_1]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_103
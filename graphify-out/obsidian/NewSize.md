---
source_file: "include/fieldgeom/api/scene.h"
type: "code"
community: "Community 355"
location: "L130"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_355
---

# NewSize

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::api::NewSize` · in [[scene.h]] · [include/fieldgeom/api/scene.h:130](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/api/scene.h:130)

```cpp
// The same design with other values for some of its parameters. Null, with `why`: it cannot be
// built. When its faces are needed, only those that changed are worked out again.
struct NewSize {
  std::string name;
  double value = 0.0;
};
```
<!-- context:end -->

## Connections
- [[changed()]] - `references` [EXTRACTED]
- [[name_33]] - `defines` [EXTRACTED]
- [[scene.h]] - `contains` [EXTRACTED]
- [[string_86]] - `references` [EXTRACTED]
- [[value_8]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_355
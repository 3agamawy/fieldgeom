---
source_file: "include/fieldgeom/brep/face_set.h"
type: "code"
community: "Community 151"
location: "L152"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_151
---

# .build_with()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::brep::FaceSet::build_with` · in [[face_set.h]] · [include/fieldgeom/brep/face_set.h:152](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/brep/face_set.h:152)

```cpp
  // `check`: null for one gap on every face.
  static std::shared_ptr<const FaceSet> build_with(const Model& model, std::uint32_t solid,
                                                   double tolerance, const ModelCheck* check,
                                                   Diagnostics& diagnostics,
                                                   const FaceSetOptions& options);
```
<!-- context:end -->

## Connections
- [[FaceSet_1]] - `method` [EXTRACTED]
- [[FaceSetbuild()]] - `calls` [INFERRED]

#graphify/code #graphify/EXTRACTED #community/Community_151
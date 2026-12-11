---
source_file: "include/fieldgeom/core/patch_id.h"
type: "code"
community: "Community 100"
location: "L50"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_100
---

# role_name()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[patch_id.h]] · [include/fieldgeom/core/patch_id.h:50](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/core/patch_id.h:50)

```cpp
// The name of a role as it is written in JSON, or nullptr for a value that is not a role.
constexpr const char* role_name(SurfaceRole r) {
  switch (r) {
    case SurfaceRole::None:
      return "none";
    case SurfaceRole::ImportedFace:
      return "imported_face";
    case SurfaceRole::PrimitiveFace:
      return "primitive_face";
    case SurfaceRole::FeatureFace:
      return "feature_face";
    case SurfaceRole::SweptCut:
      return "swept_cut";
    case SurfaceRole::CuttingFlute:
      return "cutting_flute";
    case SurfaceRole::NonCenterCore:
      return "non_center_core";
    case SurfaceRole::NeckRelief:
      return "neck_relief";
    case SurfaceRole::Shank:
      return "shank";
    case SurfaceRole::HolderTaper:
      return "holder_taper";
    case SurfaceRole::Blend:
      return "blend";
  }
  return nullptr;
}
```
<!-- context:end -->

## Connections
- [[SurfaceRole]] - `references` [EXTRACTED]
- [[is_role()]] - `calls` [EXTRACTED]
- [[patch_from_json()]] - `calls` [INFERRED]
- [[patch_id.h]] - `contains` [EXTRACTED]
- [[patch_json()_1]] - `calls` [INFERRED]
- [[write_text()]] - `calls` [INFERRED]

#graphify/code #graphify/EXTRACTED #community/Community_100
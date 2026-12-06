---
source_file: "include/fieldgeom/brep/kernel.h"
type: "code"
community: "Fixture Solid Builders"
location: "L24"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Fixture_Solid_Builders
---

# Tri

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::brep::Tri` · in [[kernel.h]] · [include/fieldgeom/brep/kernel.h:24](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/brep/kernel.h:24)

```cpp
// An answer that is allowed to say "the numbers cannot tell".
enum class Tri : std::uint8_t { No, Yes, Maybe };
```
<!-- context:end -->

## Connections
- [[FaceSetin_trim()]] - `references` [EXTRACTED]
- [[FaceSetinside_by_rays()]] - `references` [EXTRACTED]
- [[Hit]] - `references` [EXTRACTED]
- [[Maybe]] - `case_of` [EXTRACTED]
- [[No]] - `case_of` [EXTRACTED]
- [[Yes]] - `case_of` [EXTRACTED]
- [[both()]] - `references` [EXTRACTED]
- [[by_rays()]] - `references` [EXTRACTED]
- [[in_plane()]] - `references` [EXTRACTED]
- [[in_ruled()]] - `references` [EXTRACTED]
- [[in_sphere()]] - `references` [EXTRACTED]
- [[in_torus()]] - `references` [EXTRACTED]
- [[in_trim()]] - `references` [EXTRACTED]
- [[kernel.h]] - `contains` [EXTRACTED]
- [[odd()]] - `references` [EXTRACTED]
- [[on_path()]] - `references` [EXTRACTED]
- [[on_stretch()]] - `references` [EXTRACTED]
- [[positive()]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Fixture_Solid_Builders
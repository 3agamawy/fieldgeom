---
source_file: "include/fieldgeom/core/vec.h"
type: "code"
community: "Importer Registry Tests"
location: "L48"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Importer_Registry_Tests
---

# to_local()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[vec.h]] · [include/fieldgeom/core/vec.h:48](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/core/vec.h:48)

```cpp
// A world point in the frame's coordinates. As a transform: applies its inverse.
constexpr Vec3 to_local(const Frame3& f, Vec3 world) {
  const Vec3 d = world - f.origin;
  return {dot(d, f.x), dot(d, f.y), dot(d, f.z)};
}
```
<!-- context:end -->

## Connections
- [[Frame3]] - `references` [EXTRACTED]
- [[Vec3]] - `references` [EXTRACTED]
- [[dot()_2]] - `calls` [EXTRACTED]
- [[vec.h]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Importer_Registry_Tests
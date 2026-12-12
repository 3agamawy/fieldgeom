---
source_file: "include/fieldgeom/core/vec.h"
type: "code"
community: "Community 279"
location: "L63"
tags:
  - graphify/code
  - graphify/INFERRED
  - community/Community_279
---

# compose()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[vec.h]] · [include/fieldgeom/core/vec.h:63](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/core/vec.h:63)

```cpp
// The transform "first b, then a".
constexpr Frame3 compose(const Frame3& a, const Frame3& b) {
  return {to_world(a, b.origin), rotate(a, b.x), rotate(a, b.y), rotate(a, b.z)};
}
```
<!-- context:end -->

## Connections
- [[dot-place()]] - `calls` [INFERRED]
- [[Frame3]] - `references` [EXTRACTED]
- [[Readerplacement_from_mapped_item()]] - `calls` [INFERRED]
- [[Readerplacement_from_relationship()]] - `calls` [INFERRED]
- [[design()_1]] - `calls` [INFERRED]
- [[extent_of()_1]] - `calls` [INFERRED]
- [[rotate()]] - `calls` [EXTRACTED]
- [[to_world()_1]] - `calls` [EXTRACTED]
- [[vec.h]] - `contains` [EXTRACTED]
- [[visit()]] - `calls` [INFERRED]

#graphify/code #graphify/INFERRED #community/Community_279
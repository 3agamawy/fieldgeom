---
source_file: "include/fieldgeom/compile/program.h"
type: "code"
community: "Community 99"
location: "L73"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_99
---

# named()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[program.h]] · [include/fieldgeom/compile/program.h:73](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/compile/program.h:73)

```cpp
// What face number `face` of the leaf is called in a result.
inline FaceFrom named(const Leaf& leaf, std::uint32_t face) {
  if (leaf.from != nullptr && face < leaf.from->size()) return (*leaf.from)[face];
  return {leaf.source, face, leaf.instance};
}
```
<!-- context:end -->

## Connections
- [[FaceFrom]] - `references` [EXTRACTED]
- [[Leaf]] - `references` [EXTRACTED]
- [[program.h]] - `contains` [EXTRACTED]
- [[uint32_t_63]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_99
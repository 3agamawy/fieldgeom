---
source_file: "include/fieldgeom/compile/program.h"
type: "code"
community: "Community 336"
location: "L82"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_336
---

# named()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[program.h]] · [include/fieldgeom/compile/program.h:82](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/compile/program.h:82)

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
- [[patch_of()]] - `calls` [EXTRACTED]
- [[program.h]] - `contains` [EXTRACTED]
- [[uint32_t_73]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_336
---
source_file: "include/fieldgeom/view/direct.h"
type: "code"
community: "Community 441"
location: "L69"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_441
---

# Hit

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::view::Hit` · in [[direct.h]] · [include/fieldgeom/view/direct.h:69](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/view/direct.h:69)

```cpp
enum class Hit : std::uint8_t {
  None,       // the ray meets no surface
  Certified,  // it does, and that is proven
  NotProven,  // zero cannot be excluded here, and no proof was found either way
  Open,       // the field has no bound here, or the ray ran out of steps: nothing is claimed
  Cut,        // the ray enters the kept side of the cut in the material, and that is proven
};
```
<!-- context:end -->

## Connections
- [[Certified_7]] - `case_of` [EXTRACTED]
- [[Cut_6]] - `case_of` [EXTRACTED]
- [[DirectView]] - `references` [EXTRACTED]
- [[None_5]] - `case_of` [EXTRACTED]
- [[NotProven]] - `case_of` [EXTRACTED]
- [[Open_15]] - `case_of` [EXTRACTED]
- [[direct.h]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_441
---
source_file: "tests/scene_support.h"
type: "code"
community: "View Page Builder"
location: "L44"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/View_Page_Builder
---

# is_primitive()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[scene_support.h]] · [tests/scene_support.h:44](vscode://file/C:/Users/3agamawy/fieldgeom/tests/scene_support.h:44)

```cpp
inline bool is_primitive(Kind k) { return static_cast<int>(k) <= static_cast<int>(Kind::Torus); }
```
<!-- context:end -->

## Connections
- [[Kind_10]] - `references` [EXTRACTED]
- [[collect()]] - `calls` [EXTRACTED]
- [[plain_field()]] - `calls` [EXTRACTED]
- [[scene_support.h]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/View_Page_Builder
---
source_file: "include/fieldgeom/graph/feature.h"
type: "code"
community: "Fixture Part Writers"
location: "L122"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Fixture_Part_Writers
---

# RoleRule

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::graph::RoleRule` · in [[feature.h]] · [include/fieldgeom/graph/feature.h:122](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/graph/feature.h:122)

```cpp
struct RoleRule {
  std::string_view role;
  Expect expect;
  bool required;  // a feature of the kind that names no such face cannot be checked
  std::string_view meaning;
};
```
<!-- context:end -->

## Connections
- [[Expect]] - `references` [EXTRACTED]
- [[KindRule]] - `references` [EXTRACTED]
- [[expect_2]] - `defines` [EXTRACTED]
- [[feature.h]] - `contains` [EXTRACTED]
- [[meaning_1]] - `defines` [EXTRACTED]
- [[required]] - `defines` [EXTRACTED]
- [[role_7]] - `defines` [EXTRACTED]
- [[string_view_21]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Fixture_Part_Writers
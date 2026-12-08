---
source_file: "include/fieldgeom/graph/feature.h"
type: "code"
community: "Community 194"
location: "L128"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_194
---

# KindRule

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::graph::KindRule` · in [[feature.h]] · [include/fieldgeom/graph/feature.h:128](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/graph/feature.h:128)

```cpp
struct KindRule {
  std::string_view kind;
  std::string_view meaning;
  std::span<const RoleRule> roles;
  bool needs_source;  // a pattern or a mirror: it must say what it is a pattern of
};
```
<!-- context:end -->

## Connections
- [[RoleRule]] - `references` [EXTRACTED]
- [[catalogue()]] - `references` [EXTRACTED]
- [[feature.h]] - `contains` [EXTRACTED]
- [[kind_11]] - `defines` [EXTRACTED]
- [[kind_rule()]] - `references` [EXTRACTED]
- [[meaning]] - `defines` [EXTRACTED]
- [[needs_source]] - `defines` [EXTRACTED]
- [[roles]] - `defines` [EXTRACTED]
- [[span_13]] - `references` [EXTRACTED]
- [[string_view_15]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_194
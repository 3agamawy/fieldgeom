---
source_file: "include/fieldgeom/graph/feature.h"
type: "code"
community: "Fixture Part Writers"
location: "L63"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Fixture_Part_Writers
---

# RelationKind

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::graph::RelationKind` · in [[feature.h]] · [include/fieldgeom/graph/feature.h:63](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/graph/feature.h:63)

```cpp
enum class RelationKind : std::uint8_t { Owns, DependsOn, AdjacentTo, PatternOf };
```
<!-- context:end -->

## Connections
- [[AdjacentTo]] - `case_of` [EXTRACTED]
- [[DependsOn]] - `case_of` [EXTRACTED]
- [[Owns]] - `case_of` [EXTRACTED]
- [[PatternOf]] - `case_of` [EXTRACTED]
- [[Relation]] - `references` [EXTRACTED]
- [[feature.h]] - `contains` [EXTRACTED]
- [[relation_name()]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Fixture_Part_Writers
---
source_file: "include/fieldgeom/graph/feature.h"
type: "code"
community: "Fixture Part Writers"
location: "L119"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Fixture_Part_Writers
---

# Expect

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::graph::Expect` · in [[feature.h]] · [include/fieldgeom/graph/feature.h:119](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/graph/feature.h:119)

```cpp
// ------------------------------------------------------------------------------- the catalogue
// How a named face must show on the finished part for the feature to be what it says it is:
//   Some  somewhere                 a floor, a flat wall, a chamfer
//   Ring  all the way round its axis  the wall of a hole, a turned shoulder
//   None  nowhere                   the two ends of the tool of a through hole: openings
enum class Expect : std::uint8_t { Some, Ring, None };
```
<!-- context:end -->

## Connections
- [[FaceCheck]] - `references` [EXTRACTED]
- [[None_6]] - `case_of` [EXTRACTED]
- [[Ring_1]] - `case_of` [EXTRACTED]
- [[RoleRule]] - `references` [EXTRACTED]
- [[Some]] - `case_of` [EXTRACTED]
- [[expect_key()]] - `references` [EXTRACTED]
- [[expect_name()]] - `references` [EXTRACTED]
- [[expect_of()]] - `references` [EXTRACTED]
- [[feature.h]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Fixture_Part_Writers
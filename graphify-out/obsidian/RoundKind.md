---
source_file: "include/fieldgeom/feature/recognise.h"
type: "code"
community: "Community 275"
location: "L43"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_275
---

# RoundKind

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::feature::RoundKind` · in [[recognise.h]] · [include/fieldgeom/feature/recognise.h:43](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/feature/recognise.h:43)

```cpp
enum class RoundKind : std::uint8_t {
  Hole,         // a cylinder with the material outside, all the way round
  Countersink,  // a cone that widens from a hole to the face the hole opens on
  Seat,         // a cone between a wider and a narrower hole on one axis
  Boss,         // a cylinder with the material inside, all the way round: a boss, pin or spigot
  Cone,         // any other conical wall
  RoundWall,    // a wall that does not go all the way round: a rounded corner, the end of a slot
};
```
<!-- context:end -->

## Connections
- [[Boss]] - `case_of` [EXTRACTED]
- [[Cone_3]] - `case_of` [EXTRACTED]
- [[Countersink]] - `case_of` [EXTRACTED]
- [[Hole_1]] - `case_of` [EXTRACTED]
- [[Made_1]] - `references` [EXTRACTED]
- [[RoundFeature]] - `references` [EXTRACTED]
- [[RoundWall]] - `case_of` [EXTRACTED]
- [[Seat]] - `case_of` [EXTRACTED]
- [[entry()_1]] - `references` [EXTRACTED]
- [[recognise.h]] - `contains` [EXTRACTED]
- [[round_kind_name()]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_275
---
source_file: "include/fieldgeom/feature/recognise.h"
type: "code"
community: "Community 416"
location: "L57"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_416
---

# RoundEnd

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::feature::RoundEnd` · in [[recognise.h]] · [include/fieldgeom/feature/recognise.h:57](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/feature/recognise.h:57)

```cpp
// What is at one end of a wall.
enum class RoundEnd : std::uint8_t {
  Open,     // a flat face square to the axis goes on outside the rim: a hole opens on it, a boss
            // stands on it
  Flat,     // a flat face square to the axis fills the rim: the floor of a hole, the top of a boss
  Step,     // a flat face inside the rim that does not fill it: a step, or a smaller hole in it
  Widens,   // a cone on the same axis that widens away from the wall
  Narrows,  // a cone on the same axis that narrows away from the wall
  Wall,     // a cone's end: the cylinder it runs into, of the rim's own radius
  Apex,     // a cone's end: its apex
  Other,    // anything else: a face that is not flat or not square to the axis, or several kinds
};
```
<!-- context:end -->

## Connections
- [[dot-end()]] - `references` [EXTRACTED]
- [[Apex_3]] - `case_of` [EXTRACTED]
- [[Flat_3]] - `case_of` [EXTRACTED]
- [[Narrows]] - `case_of` [EXTRACTED]
- [[Open_14]] - `case_of` [EXTRACTED]
- [[Other_5]] - `case_of` [EXTRACTED]
- [[RoundFeature]] - `references` [EXTRACTED]
- [[Step_10]] - `case_of` [EXTRACTED]
- [[Wall_1]] - `references` [EXTRACTED]
- [[Wall_3]] - `case_of` [EXTRACTED]
- [[Widens]] - `case_of` [EXTRACTED]
- [[recognise.h]] - `contains` [EXTRACTED]
- [[round_end_name()]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_416
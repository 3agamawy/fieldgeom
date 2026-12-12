---
source_file: "src/view/direct.cpp"
type: "code"
community: "Community 411"
location: "L99"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_411
---

# Mode

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[direct.cpp]] · [src/view/direct.cpp:99](vscode://file/C:/Users/3agamawy/fieldgeom/src/view/direct.cpp:99)

```cpp
enum class Mode : std::uint8_t {
  March,    // ask at t, and move on by what the field says is free
  Ahead1,   // next to the surface: is the ray inside half a tolerance further on?
  Ahead2,   // ... or a whole tolerance further on?
  Close,    // outside at lo, inside at hi: halve
  Final,    // ask once more at the place of the hit, with the gradient
  SpanOut,  // the equations gave the entry: just before it the ray must be outside
  SpanIn,   // ... and just behind it inside
  CutIn,    // the ray enters the kept side of the cut here: is it in the material?
  Done,
};
```
<!-- context:end -->

## Connections
- [[Ahead1]] - `case_of` [EXTRACTED]
- [[Ahead2]] - `case_of` [EXTRACTED]
- [[Close]] - `case_of` [EXTRACTED]
- [[CutIn]] - `case_of` [EXTRACTED]
- [[Done_2]] - `case_of` [EXTRACTED]
- [[Final]] - `case_of` [EXTRACTED]
- [[March]] - `case_of` [EXTRACTED]
- [[SpanIn]] - `case_of` [EXTRACTED]
- [[SpanOut]] - `case_of` [EXTRACTED]
- [[Walker]] - `references` [EXTRACTED]
- [[direct.cpp]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_411
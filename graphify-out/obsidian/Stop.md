---
source_file: "src/dfm/dfm.cpp"
type: "code"
community: "Community 211"
location: "L48"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_211
---

# Stop

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[dfm.cpp]] · [src/dfm/dfm.cpp:48](vscode://file/C:/Users/3agamawy/fieldgeom/src/dfm/dfm.cpp:48)

```cpp
struct Stop {
  double t = 0.0;
  bool met = false;     // the surface is within `hit` of the place at t, or was passed there
  bool unsure = false;  // too many steps, or the field had no answer: counted as met
  double first = 0.0;   // how far the line's first place is from the surface, on the side asked
  eval::Sample sample;  // the field at the place it stopped
};
```
<!-- context:end -->

## Connections
- [[Sample_20]] - `references` [EXTRACTED]
- [[dfm.cpp]] - `contains` [EXTRACTED]
- [[first_5]] - `defines` [EXTRACTED]
- [[follow()_2]] - `references` [EXTRACTED]
- [[met_1]] - `defines` [EXTRACTED]
- [[sample_21]] - `defines` [EXTRACTED]
- [[t_4]] - `defines` [EXTRACTED]
- [[unsure_1]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_211
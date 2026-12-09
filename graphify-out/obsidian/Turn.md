---
source_file: "tests/bezier_test.cpp"
type: "code"
community: "Community 207"
location: "L749"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_207
---

# Turn

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[bezier_test.cpp]] · [tests/bezier_test.cpp:749](vscode://file/C:/Users/3agamawy/fieldgeom/tests/bezier_test.cpp:749)

```cpp
// ---------------------------------------------------------------------------------- ellipses
// A stretch of an ellipse from the angle u0 on, of each of the four kinds.
struct Turn {
  fg::brep::Stretch st;
  double u0 = 0.0;
  double angle = 0.0;
};
```
<!-- context:end -->

## Connections
- [[Stretch]] - `references` [EXTRACTED]
- [[angle_1]] - `defines` [EXTRACTED]
- [[bezier_test.cpp]] - `contains` [EXTRACTED]
- [[random_turn()]] - `references` [EXTRACTED]
- [[st_1]] - `defines` [EXTRACTED]
- [[u0_2]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_207
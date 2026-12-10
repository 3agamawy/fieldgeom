---
source_file: "src/boundary/curves.cpp"
type: "code"
community: "Community 328"
location: "L36"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_328
---

# Outline

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[curves.cpp]] · [src/boundary/curves.cpp:36](vscode://file/C:/Users/3agamawy/fieldgeom/src/boundary/curves.cpp:36)

```cpp
// ------------------------------------------------------------------ outlines around one axis
// The surface in the half plane through the axis, as (distance from the axis, height): a straight
// line or a circle.
struct Outline {
  bool round = false;
  double p = 0.0, z = 0.0;    // a point of the line, or the centre
  double dp = 0.0, dz = 0.0;  // line: its direction, length 1
  double r = 0.0;
};
```
<!-- context:end -->

## Connections
- [[curves.cpp]] - `contains` [EXTRACTED]
- [[dp]] - `defines` [EXTRACTED]
- [[dz_1]] - `defines` [EXTRACTED]
- [[meet_flat()]] - `references` [EXTRACTED]
- [[outline()_1]] - `references` [EXTRACTED]
- [[p_4]] - `defines` [EXTRACTED]
- [[r_5]] - `defines` [EXTRACTED]
- [[round_3]] - `defines` [EXTRACTED]
- [[z_17]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_328
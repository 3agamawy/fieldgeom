---
source_file: "include/fieldgeom/prim/formula.h"
type: "code"
community: "Community 214"
location: "L55"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_214
---

# Step

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::prim::formula::Step` · in [[primformula.h]] · [include/fieldgeom/prim/formula.h:55](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/prim/formula.h:55)

```cpp
// One step, with its simple shape in its place. Sizes are in world millimetres.
struct alignas(16) Step {
  float at[3];            // the origin of the shape, from the design's centre
  float off;              // its value is off by at most off * (|q| + size)
  float rest[3];          // what float32 leaves of `at`
  float size;             // about how large it is
  float k[4];             // the sizes
  std::uint16_t shape;    // prim::Shape or kPlate
  std::uint16_t upright;  // own axes and world axes are the same
  std::uint16_t op;
  std::uint16_t flip;  // the metal is outside of it
  float round;
  // Faces of a cut that are beyond the whole part, a bit for each: there the cut goes on without
  // end.
  std::uint32_t open;
  float turn[12];  // world to own axes, by rows of four. Only where it is not upright
};
```
<!-- context:end -->

## Connections
- [[Formula]] - `references` [EXTRACTED]
- [[View_1]] - `references` [EXTRACTED]
- [[around_low_end()]] - `references` [EXTRACTED]
- [[at_7]] - `defines` [EXTRACTED]
- [[beside()]] - `references` [EXTRACTED]
- [[beyond()]] - `references` [EXTRACTED]
- [[distance()]] - `references` [EXTRACTED]
- [[flip_1]] - `defines` [EXTRACTED]
- [[foot()_2]] - `references` [EXTRACTED]
- [[into()]] - `references` [EXTRACTED]
- [[k_3]] - `defines` [EXTRACTED]
- [[near_of()_1]] - `references` [EXTRACTED]
- [[off_3]] - `defines` [EXTRACTED]
- [[off_at()]] - `references` [EXTRACTED]
- [[op_3]] - `defines` [EXTRACTED]
- [[open_4]] - `defines` [EXTRACTED]
- [[out_of()]] - `references` [EXTRACTED]
- [[primformula.h]] - `contains` [EXTRACTED]
- [[read()_1]] - `references` [EXTRACTED]
- [[rest]] - `defines` [EXTRACTED]
- [[round]] - `defines` [EXTRACTED]
- [[shape_15]] - `defines` [EXTRACTED]
- [[size_2]] - `defines` [EXTRACTED]
- [[step_of()]] - `references` [EXTRACTED]
- [[turn_2]] - `defines` [EXTRACTED]
- [[uint16_t_1]] - `references` [EXTRACTED]
- [[uint32_t_26]] - `references` [EXTRACTED]
- [[upright]] - `defines` [EXTRACTED]
- [[within()]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_214
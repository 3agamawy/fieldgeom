---
source_file: "include/fieldgeom/prim/formula.h"
type: "code"
community: "Community 214"
location: "L63"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_214
---

# Step

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::prim::formula::Step` · in [[primformula.h]] · [include/fieldgeom/prim/formula.h:63](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/prim/formula.h:63)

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
- [[dot-plate()]] - `references` [EXTRACTED]
- [[dot-put()]] - `references` [EXTRACTED]
- [[Formula]] - `references` [EXTRACTED]
- [[View_1]] - `references` [EXTRACTED]
- [[along_cone()]] - `references` [EXTRACTED]
- [[around_low_end()]] - `references` [EXTRACTED]
- [[at_17]] - `defines` [EXTRACTED]
- [[beside()]] - `references` [EXTRACTED]
- [[beyond()]] - `references` [EXTRACTED]
- [[distance()]] - `references` [EXTRACTED]
- [[flip_1]] - `defines` [EXTRACTED]
- [[foot()_2]] - `references` [EXTRACTED]
- [[foot_on()]] - `references` [EXTRACTED]
- [[into()]] - `references` [EXTRACTED]
- [[k_2]] - `defines` [EXTRACTED]
- [[near_of()]] - `references` [EXTRACTED]
- [[off_4]] - `defines` [EXTRACTED]
- [[off_at()]] - `references` [EXTRACTED]
- [[op_5]] - `defines` [EXTRACTED]
- [[open_3]] - `defines` [EXTRACTED]
- [[out_of()]] - `references` [EXTRACTED]
- [[primformula.h]] - `contains` [EXTRACTED]
- [[read()_1]] - `references` [EXTRACTED]
- [[rest_2]] - `defines` [EXTRACTED]
- [[round_1]] - `defines` [EXTRACTED]
- [[shape_10]] - `defines` [EXTRACTED]
- [[size_4]] - `defines` [EXTRACTED]
- [[stduint32_t face_count()]] - `references` [EXTRACTED]
- [[step_of()]] - `references` [EXTRACTED]
- [[turn_5]] - `defines` [EXTRACTED]
- [[uint16_t_1]] - `references` [EXTRACTED]
- [[uint32_t_46]] - `references` [EXTRACTED]
- [[upright]] - `defines` [EXTRACTED]
- [[within()]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_214
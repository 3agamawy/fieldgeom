---
source_file: "include/fieldgeom/brep/brick_parts.h"
type: "code"
community: "Community 269"
location: "L109"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_269
---

# FaceT

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::brep::brick::FaceT` · in [[brick_parts.h]] · [include/fieldgeom/brep/brick_parts.h:109](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/brep/brick_parts.h:109)

```cpp
template <class R>
struct FaceT {
  P<R> o, z;
  P<R> lo, hi;  // a box around it
  R r, big;
  R c1, s1, tip;  // a cone: r at o, the cosine and sine of its half angle, how far o is past the
                  // plane of the tip, times c1
  R sense;
  R err;
  std::uint32_t kind;
  std::uint32_t name;
  std::uint32_t first;  // its boundary, in PartsT::uses
  std::uint32_t count;  // none: the face is the whole surface
};
```
<!-- context:end -->

## Connections
- [[dot-beats()]] - `references` [EXTRACTED]
- [[dot-feet()]] - `references` [EXTRACTED]
- [[Engine]] - `references` [EXTRACTED]
- [[P]] - `references` [EXTRACTED]
- [[PartsT]] - `references` [EXTRACTED]
- [[Tables]] - `references` [EXTRACTED]
- [[big_1]] - `defines` [EXTRACTED]
- [[brick_parts.h]] - `contains` [EXTRACTED]
- [[c1_1]] - `defines` [EXTRACTED]
- [[count_9]] - `defines` [EXTRACTED]
- [[err_4]] - `defines` [EXTRACTED]
- [[feet_of()]] - `references` [EXTRACTED]
- [[first_7]] - `defines` [EXTRACTED]
- [[foot()_1]] - `references` [EXTRACTED]
- [[hi_12]] - `defines` [EXTRACTED]
- [[kind_16]] - `defines` [EXTRACTED]
- [[lo_13]] - `defines` [EXTRACTED]
- [[name_25]] - `defines` [EXTRACTED]
- [[o_4]] - `defines` [EXTRACTED]
- [[r_1]] - `defines` [EXTRACTED]
- [[s1_1]] - `defines` [EXTRACTED]
- [[sense_2]] - `defines` [EXTRACTED]
- [[spread()]] - `references` [EXTRACTED]
- [[tip]] - `defines` [EXTRACTED]
- [[uint32_t_4]] - `references` [EXTRACTED]
- [[z_13]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_269
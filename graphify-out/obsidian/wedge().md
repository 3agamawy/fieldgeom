---
source_file: "include/fieldgeom/prim/formula.h"
type: "code"
community: "Community 253"
location: "L572"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_253
---

# wedge()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[primformula.h]] · [include/fieldgeom/prim/formula.h:572](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/prim/formula.h:572)

```cpp
// Metal beyond two planes is at least as far as the line where they meet. `e`: how far off they
// are. Puts it into `lo`, with the way to the line, if it is more and no more than `most`.
FG_HOT void wedge(V a, V b, float e, float most, float& lo, V& line) {
  const float aa = a.x * a.x + a.y * a.y + a.z * a.z;
  const float bb = b.x * b.x + b.y * b.y + b.z * b.z;
  const float ab = a.x * b.x + a.y * b.y + a.z * b.z;
  const float det = aa * bb - ab * ab;
  if (!(det > 0.02F * aa * bb) || aa <= ab || bb <= ab) {
    return;
  }
  const V way = sum(times(bb * (aa - ab) / det, a), times(aa * (bb - ab) / det, b));
  const float d = length(way);
  const float off = 4.0F * e * (1.0F + d / sqrtf(aa) + d / sqrtf(bb)) * (aa * bb / det);
  if (min_of(d - off, most) > lo) {
    lo = min_of(d - off, most);
    line = way;
  }
}
```
<!-- context:end -->

## Connections
- [[FG_HOT_1]] - `references` [EXTRACTED]
- [[V]] - `references` [EXTRACTED]
- [[greatest()]] - `calls` [EXTRACTED]
- [[length()_1]] - `calls` [EXTRACTED]
- [[min_of()]] - `calls` [EXTRACTED]
- [[primformula.h]] - `contains` [EXTRACTED]
- [[times()_2]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_253
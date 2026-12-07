---
source_file: "include/fieldgeom/brep/brick_parts.h"
type: "code"
community: "Community 11"
location: "L375"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_11
---

# beaten()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[brick_parts.h]] · [include/fieldgeom/brep/brick_parts.h:375](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/brep/brick_parts.h:375)

```cpp
// Is a corner never the nearest point for points within X of c, because a curve that ends there
// goes on towards them?
template <class R>
FG_HD bool beaten(const PartsT<R>& parts, const UseT<R>& u, const P<R>& c, R X) {
  for (std::uint32_t i = 0; i < u.by_count; ++i) {
    const std::uint32_t e = parts.ends[u.by + i];
    const CurveT<R>& k = parts.curves[e >> 1];
    if (k.kind == kLine) {
      const R a = dot(c - k.o, k.z);
      if (((e & 1U) == 0U ? a : k.len - a) > X + k.err) {
        return true;
      }
    } else if (span(k, c, X) == kWhole) {
      return true;
    }
  }
  return false;
}
```
<!-- context:end -->

## Connections
- [[dot-use_stays()]] - `calls` [INFERRED]
- [[dot-vote_stays()]] - `calls` [INFERRED]
- [[FG_HD_1]] - `references` [EXTRACTED]
- [[P]] - `references` [EXTRACTED]
- [[PartsT]] - `references` [EXTRACTED]
- [[UseT]] - `references` [EXTRACTED]
- [[brick_parts.h]] - `contains` [EXTRACTED]
- [[curve()_1]] - `calls` [EXTRACTED]
- [[dot()]] - `calls` [EXTRACTED]
- [[span()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_11
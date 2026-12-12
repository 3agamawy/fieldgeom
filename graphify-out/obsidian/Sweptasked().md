---
source_file: "src/sweep/sweep.cpp"
type: "code"
community: "Community 40"
location: "L336"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_40
---

# Swept::asked()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::sweep::Swept::asked` · in [[sweep.cpp]] · [src/sweep/sweep.cpp:336](vscode://file/C:/Users/3agamawy/fieldgeom/src/sweep/sweep.cpp:336)

```cpp
std::size_t Swept::asked(const Vec3& p) const {
  const double hi = plain(IVec3(p), true, false).value.hi();
  std::size_t n = 0;
  for (const Box3& b : boxes_) {
    const double lb = away(b, IVec3(p));
    n += (lb > 0.0 && lb > hi) ? 0 : 1;
  }
  return n;
}
```
<!-- context:end -->

## Connections
- [[Swept]] - `method` [EXTRACTED]
- [[Vec3]] - `references` [EXTRACTED]
- [[away()_1]] - `calls` [EXTRACTED]
- [[size_t_54]] - `references` [EXTRACTED]
- [[sweep.cpp]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_40
---
source_file: "src/boundary/table.cpp"
type: "code"
community: "Community 74"
location: "L102"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_74
---

# overlap()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[table.cpp]] · [src/boundary/table.cpp:102](vscode://file/C:/Users/3agamawy/fieldgeom/src/boundary/table.cpp:102)

```cpp
bool overlap(const Box3& a, const Box3& b, Box3& out) {
  out = {{std::max(a.lo.x, b.lo.x), std::max(a.lo.y, b.lo.y), std::max(a.lo.z, b.lo.z)},
         {std::min(a.hi.x, b.hi.x), std::min(a.hi.y, b.hi.y), std::min(a.hi.z, b.hi.z)}};
  return out.lo.x <= out.hi.x && out.lo.y <= out.hi.y && out.lo.z <= out.hi.z;
}
```
<!-- context:end -->

## Connections
- [[dot-curves()]] - `calls` [EXTRACTED]
- [[dot-hold_against_the_formula()]] - `calls` [EXTRACTED]
- [[dot-stretches()]] - `calls` [EXTRACTED]
- [[Box3]] - `references` [EXTRACTED]
- [[table.cpp]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_74
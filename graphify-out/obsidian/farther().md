---
source_file: "src/eval/reference.cpp"
type: "code"
community: "Community 51"
location: "L171"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_51
---

# farther()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[reference.cpp]] · [src/eval/reference.cpp:171](vscode://file/C:/Users/3agamawy/fieldgeom/src/eval/reference.cpp:171)

```cpp
// The slot of a solid that was not asked: no surface of it is nearer than `away`, above 0.
Slot farther(std::uint32_t leaf, double away) {
  Slot s;
  s.f = Interval(away, kInf);
  s.lower_ok = true;
  s.winner = leaf;
  return s;
}
```
<!-- context:end -->

## Connections
- [[Slot_2]] - `references` [EXTRACTED]
- [[evaluate_with()]] - `calls` [EXTRACTED]
- [[reference.cpp]] - `contains` [EXTRACTED]
- [[uint32_t_66]] - `references` [EXTRACTED]
- [[witness()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_51
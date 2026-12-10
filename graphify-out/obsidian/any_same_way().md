---
source_file: "src/brep/check.cpp"
type: "code"
community: "Community 117"
location: "L290"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_117
---

# any_same_way()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[brepcheck.cpp]] · [src/brep/check.cpp:290](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/check.cpp:290)

```cpp
// Is an edge of the shell used twice, both times in the same direction?
bool any_same_way(const Model& m, const Shell& shell, Scratch& s) {
  for (const std::uint32_t fi : shell.faces) {
    if (fi >= m.faces.size()) continue;
    for (const Loop& loop : m.faces[fi].loops) {
      for (const CoEdge& ce : loop.coedges) {
        if (!valid(m, ce)) continue;
        if (s.uses[ce.edge]++ == 0) s.touched_edges.push_back(ce.edge);
        if (!ce.reversed) ++s.forward[ce.edge];
      }
    }
  }
  bool any = false;
  for (const std::uint32_t e : s.touched_edges) {
    any = any || (s.uses[e] == 2 && s.forward[e] != 1);
    s.uses[e] = 0;
    s.forward[e] = 0;
  }
  s.touched_edges.clear();
  return any;
}
```
<!-- context:end -->

## Connections
- [[Model_5]] - `references` [EXTRACTED]
- [[Scratch_2]] - `references` [EXTRACTED]
- [[Shell]] - `references` [EXTRACTED]
- [[brepcheck.cpp]] - `contains` [EXTRACTED]
- [[turn_loops()]] - `calls` [EXTRACTED]
- [[valid()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_117
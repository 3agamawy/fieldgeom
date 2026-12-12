---
source_file: "src/boundary/table.cpp"
type: "code"
community: "Community 20"
location: "L637"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_20
---

# .leaving()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[table.cpp]] · [src/boundary/table.cpp:637](vscode://file/C:/Users/3agamawy/fieldgeom/src/boundary/table.cpp:637)

```cpp
  // The way an edge leaves a corner: at its start when the loop runs along it.
  Vec3 leaving(const Half& h, bool at_start) const {
    const Edge& e = edges_[h.edge];
    const Curve& k = curves_[e.curve];
    const double part = std::min(0.1 * (e.t1 - e.t0), 1e-2 / k.speed());
    const bool low = use_of(h).forward == at_start;
    return unit(k.at(low ? e.t0 + part : e.t1 - part) - k.at(low ? e.t0 : e.t1));
  }
```
<!-- context:end -->

## Connections
- [[dot-at()_1]] - `calls` [INFERRED]
- [[dot-join()_2]] - `calls` [EXTRACTED]
- [[dot-speed()]] - `calls` [INFERRED]
- [[dot-use_of()]] - `calls` [EXTRACTED]
- [[Builder_1]] - `method` [EXTRACTED]
- [[Half]] - `references` [EXTRACTED]
- [[Vec3]] - `references` [EXTRACTED]
- [[unit()_3]] - `calls` [INFERRED]

#graphify/code #graphify/EXTRACTED #community/Community_20
---
source_file: "src/graph/fingerprint.cpp"
type: "code"
community: "Community 131"
location: "L267"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_131
---

# turned_round()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[graphfingerprint.cpp]] · [src/graph/fingerprint.cpp:267](vscode://file/C:/Users/3agamawy/fieldgeom/src/graph/fingerprint.cpp:267)

```cpp
// One direction for d and for -d: the first coordinate that is not zero is positive.
bool turned_round(Vec3 d) {
  for (const double v : {d.x, d.y, d.z}) {
    if (std::fabs(v) <= 1e-12) continue;
    return v < 0.0;
  }
  return false;
}
```
<!-- context:end -->

## Connections
- [[dot-leaf()_1]] - `calls` [EXTRACTED]
- [[Vec3]] - `references` [EXTRACTED]
- [[either_way()]] - `calls` [EXTRACTED]
- [[graphfingerprint.cpp]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_131
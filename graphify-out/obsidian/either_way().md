---
source_file: "src/graph/fingerprint.cpp"
type: "code"
community: "Community 131"
location: "L274"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_131
---

# either_way()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[graphfingerprint.cpp]] · [src/graph/fingerprint.cpp:274](vscode://file/C:/Users/3agamawy/fieldgeom/src/graph/fingerprint.cpp:274)

```cpp
Vec3 either_way(Vec3 d) { return turned_round(d) ? -d : d; }
```
<!-- context:end -->

## Connections
- [[Vec3]] - `references` [EXTRACTED]
- [[comes_before()]] - `calls` [EXTRACTED]
- [[from_axis()]] - `calls` [EXTRACTED]
- [[graphfingerprint.cpp]] - `contains` [EXTRACTED]
- [[turned_round()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_131
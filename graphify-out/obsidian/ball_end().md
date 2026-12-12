---
source_file: "src/sweep/profile.cpp"
type: "code"
community: "Community 40"
location: "L25"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_40
---

# ball_end()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[profile.cpp]] · [src/sweep/profile.cpp:25](vscode://file/C:/Users/3agamawy/fieldgeom/src/sweep/profile.cpp:25)

```cpp
Profile ball_end(double radius, double length) { return {{cutting_stage(radius, radius, length)}}; }
```
<!-- context:end -->

## Connections
- [[Profile_7]] - `references` [EXTRACTED]
- [[The tool]] - `references` [INFERRED]
- [[cutting_stage()]] - `calls` [EXTRACTED]
- [[profile.cpp]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_40
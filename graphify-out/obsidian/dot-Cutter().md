---
source_file: "src/mesh/faces.cpp"
type: "code"
community: "Community 241"
location: "L25"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_241
---

# .Cutter()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[faces.cpp]] · [src/mesh/faces.cpp:25](vscode://file/C:/Users/3agamawy/fieldgeom/src/mesh/faces.cpp:25)

```cpp
  Cutter(Surface& surface, const eval::Evaluator& evaluator, JobContext& job)
      : s_(surface), evaluator_(evaluator), job_(job) {}
```
<!-- context:end -->

## Connections
- [[Cutter]] - `method` [EXTRACTED]
- [[Evaluator]] - `references` [EXTRACTED]
- [[JobContext]] - `references` [EXTRACTED]
- [[Surface_10]] - `references` [EXTRACTED]
- [[cut_at_faces()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_241
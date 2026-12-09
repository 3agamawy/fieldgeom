---
source_file: "src/mesh/faces.cpp"
type: "code"
community: "Community 272"
location: "L238"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_272
---

# cut_at_faces()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[faces.cpp]] · [src/mesh/faces.cpp:238](vscode://file/C:/Users/3agamawy/fieldgeom/src/mesh/faces.cpp:238)

```cpp
void cut_at_faces(Surface& surface, const eval::Evaluator& evaluator, JobContext& job) {
  Cutter(surface, evaluator, job).run();
}
```
<!-- context:end -->

## Connections
- [[dot-Cutter()]] - `calls` [EXTRACTED]
- [[Evaluator]] - `references` [EXTRACTED]
- [[JobContext]] - `references` [EXTRACTED]
- [[Surface_15]] - `references` [EXTRACTED]
- [[extract()]] - `calls` [INFERRED]
- [[faces.cpp]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_272
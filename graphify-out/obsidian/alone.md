---
source_file: "src/api/gpu_evaluator.cpp"
type: "code"
community: "Community 325"
location: "L54"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_325
---

# alone

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[gpu_evaluator.cpp]] · [src/api/gpu_evaluator.cpp:54](vscode://file/C:/Users/3agamawy/fieldgeom/src/api/gpu_evaluator.cpp:54)

```cpp
  // One solid: what its gaps add at each place instead (docs/specs/P2.md, section 14). Null with
  // several, which may be near each other's gaps.
  std::shared_ptr<const brep::FaceSet> alone;
```
<!-- context:end -->

## Connections
- [[impl__1]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_325
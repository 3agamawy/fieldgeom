---
source_file: "src/mesh/surface.cpp"
type: "code"
community: "Community 179"
location: "L854"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_179
---

# kSteps

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[surface.cpp]] · [src/mesh/surface.cpp:854](vscode://file/C:/Users/3agamawy/fieldgeom/src/mesh/surface.cpp:854)

```cpp
  // The bar never goes back. The search for the surface takes its first tenth, and each round
  // half of what is left: the steps of the round one after the other, each by how many of the
  // points it asked have their answers.
  static constexpr int kSteps = 5;
```
<!-- context:end -->

## Connections
- [[Builder]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_179
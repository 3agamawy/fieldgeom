---
source_file: "tests/scene_support.h"
type: "code"
community: "Diagnostic Severity"
location: "L330"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Diagnostic_Severity
---

# Scene

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::test::Scene` · in [[scene_support.h]] · [tests/scene_support.h:330](vscode://file/C:/Users/3agamawy/fieldgeom/tests/scene_support.h:330)

```cpp
struct Scene {
  Graph graph;
  NodeId root;
};
```
<!-- context:end -->

## Connections
- [[Graph]] - `references` [EXTRACTED]
- [[NodeId]] - `references` [EXTRACTED]
- [[graph_3]] - `defines` [EXTRACTED]
- [[random_scene()]] - `references` [EXTRACTED]
- [[root_5]] - `defines` [EXTRACTED]
- [[scene_support.h]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Diagnostic_Severity
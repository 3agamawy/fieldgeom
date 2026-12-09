---
source_file: "src/mesh/elements.h"
type: "code"
community: "Community 317"
location: "L23"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_317
---

# Segment

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[elements.h]] · [src/mesh/elements.h:23](vscode://file/C:/Users/3agamawy/fieldgeom/src/mesh/elements.h:23)

```cpp
    Plane,    // v = the plane's four numbers, with its distance moved by the offset
    BoxPart,  // a face of a box, or a rounded edge or corner of one that was grown
    Segment,  // turned about z: the line from (v0, v1) to (v2, v3) with the normal (v4, v5)
```
<!-- context:end -->

## Connections
- [[Kind_4]] - `case_of` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_317
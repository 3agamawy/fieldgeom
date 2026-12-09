---
source_file: "src/boundary/curves.h"
type: "code"
community: "Community 74"
location: "L34"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_74
---

# big

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[curves.h]] · [src/boundary/curves.h:34](vscode://file/C:/Users/3agamawy/fieldgeom/src/boundary/curves.h:34)

```cpp
  Frame3 f;          // as brep::Surface has it. A cone's radius grows along z
  double r = 0.0;    // cylinder, sphere: the radius. Cone: at the origin. Torus: the tube
  double big = 0.0;  // torus: the radius of the tube's centre circle
```
<!-- context:end -->

## Connections
- [[Carrier]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_74
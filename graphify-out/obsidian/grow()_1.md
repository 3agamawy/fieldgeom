---
source_file: "tools/gen_step_fixtures.py"
type: "code"
community: "Expected Geometry Data"
location: "L1108"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Expected_Geometry_Data
---

# grow()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[gen_step_fixtures.py]] · [tools/gen_step_fixtures.py:1108](vscode://file/C:/Users/3agamawy/fieldgeom/tools/gen_step_fixtures.py:1108)

```python
    def grow(b, p):
        for i in range(3):
            b[0][i] = min(b[0][i], p[i])
            b[1][i] = max(b[1][i], p[i])
```
<!-- context:end -->

## Connections
- [[emit_solid()]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Expected_Geometry_Data
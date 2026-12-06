---
source_file: "tools/gen_step_fixtures.py"
type: "code"
community: "Expected Geometry Data"
location: "L357"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Expected_Geometry_Data
---

# reversed_loop()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[gen_step_fixtures.py]] · [tools/gen_step_fixtures.py:357](vscode://file/C:/Users/3agamawy/fieldgeom/tools/gen_step_fixtures.py:357)

```python
def reversed_loop(loop):
    if loop[0] == 'v':
        return loop
    return [(e, not fwd) for (e, fwd) in reversed(loop)]
```
<!-- context:end -->

## Connections
- [[emit_solid()]] - `calls` [EXTRACTED]
- [[gen_step_fixtures.py]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Expected_Geometry_Data
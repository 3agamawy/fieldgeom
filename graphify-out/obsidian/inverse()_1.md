---
source_file: "tools/gen_step_fixtures.py"
type: "code"
community: "Diagnostics Test Helpers"
location: "L90"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Diagnostics_Test_Helpers
---

# inverse()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[gen_step_fixtures.py]] · [tools/gen_step_fixtures.py:90](vscode://file/C:/Users/3agamawy/fieldgeom/tools/gen_step_fixtures.py:90)

```python
def inverse(f):
    o, x, y, z = f
    return ((-dot(o, x), -dot(o, y), -dot(o, z)), (x[0], y[0], z[0]), (x[1], y[1], z[1]),
            (x[2], y[2], z[2]))
```
<!-- context:end -->

## Connections
- [[dot()_4]] - `calls` [EXTRACTED]
- [[gen_step_fixtures.py]] - `contains` [EXTRACTED]
- [[place()_2]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Diagnostics_Test_Helpers
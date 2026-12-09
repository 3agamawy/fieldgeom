---
source_file: "tools/gen_step_fixtures.py"
type: "code"
community: "Diagnostics Test Helpers"
location: "L951"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Diagnostics_Test_Helpers
---

# Units

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[gen_step_fixtures.py]] · [tools/gen_step_fixtures.py:951](vscode://file/C:/Users/3agamawy/fieldgeom/tools/gen_step_fixtures.py:951)

```python
class Units:
    def __init__(self, length='mm', angle='rad'):
        self.length, self.angle = length, angle
        self.len = {'mm': 1.0, 'inch': 25.4, 'm': 1000.0}[length]
        self.ang = {'rad': 1.0, 'deg': 0.017453292519943295}[angle]
```
<!-- context:end -->

## Connections
- [[dot-__init__()_10]] - `method` [EXTRACTED]
- [[gen_step_fixtures.py]] - `contains` [EXTRACTED]
- [[single()]] - `calls` [EXTRACTED]
- [[single_unbalanced()]] - `calls` [EXTRACTED]
- [[write_assembly()]] - `calls` [EXTRACTED]
- [[write_parts()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Diagnostics_Test_Helpers
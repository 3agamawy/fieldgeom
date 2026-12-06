---
source_file: "tools/gen_step_fixtures.py"
type: "code"
community: "Fixture Part Writers"
location: "L685"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Fixture_Part_Writers
---

# Units

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[gen_step_fixtures.py]] · [tools/gen_step_fixtures.py:685](vscode://file/C:/Users/3agamawy/fieldgeom/tools/gen_step_fixtures.py:685)

```python
class Units:
    def __init__(self, length='mm', angle='rad'):
        self.length, self.angle = length, angle
        self.len = {'mm': 1.0, 'inch': 25.4, 'm': 1000.0}[length]
        self.ang = {'rad': 1.0, 'deg': 0.017453292519943295}[angle]
```
<!-- context:end -->

## Connections
- [[dot-__init__()_3]] - `method` [EXTRACTED]
- [[gen_step_fixtures.py]] - `contains` [EXTRACTED]
- [[single()]] - `calls` [EXTRACTED]
- [[single_unbalanced()]] - `calls` [EXTRACTED]
- [[write_assembly()_1]] - `calls` [EXTRACTED]
- [[write_parts()_1]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Fixture_Part_Writers
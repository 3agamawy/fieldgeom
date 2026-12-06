---
source_file: "tools/gen_step_fixtures.py"
type: "code"
community: "Expected Geometry Data"
location: "L1407"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Expected_Geometry_Data
---

# no_part()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[gen_step_fixtures.py]] · [tools/gen_step_fixtures.py:1407](vscode://file/C:/Users/3agamawy/fieldgeom/tools/gen_step_fixtures.py:1407)

```python
    # --- a solid that no representation lists, and a shape without units -------------------------
    def no_part(xp, name=''):
        return dict(name=name, length=1.0, angle=1.0, stated=-1.0, measured=-1.0, solids=[xp])
```
<!-- context:end -->

## Connections
- [[write_parts()_1]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Expected_Geometry_Data
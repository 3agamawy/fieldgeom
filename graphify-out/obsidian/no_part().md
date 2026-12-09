---
source_file: "tools/gen_step_fixtures.py"
type: "code"
community: "Community 199"
location: "L1686"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_199
---

# no_part()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[gen_step_fixtures.py]] · [tools/gen_step_fixtures.py:1686](vscode://file/C:/Users/3agamawy/fieldgeom/tools/gen_step_fixtures.py:1686)

```python
    # --- a solid that no representation lists, and a shape without units -------------------------
    def no_part(xp, name=''):
        return dict(name=name, length=1.0, angle=1.0, stated=-1.0, measured=-1.0, solids=[xp])
```
<!-- context:end -->

## Connections
- [[write_parts()]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_199
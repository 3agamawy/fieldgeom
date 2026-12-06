---
source_file: "tools/gen_step_fixtures.py"
type: "code"
community: "Fixture Shell Emission"
location: "L1048"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Fixture_Shell_Emission
---

# vec3()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[gen_step_fixtures.py]] · [tools/gen_step_fixtures.py:1048](vscode://file/C:/Users/3agamawy/fieldgeom/tools/gen_step_fixtures.py:1048)

```python
def vec3(v):
    return '{%s, %s, %s}' % tuple(hx(c) for c in v)
```
<!-- context:end -->

## Connections
- [[dump_geo()]] - `calls` [EXTRACTED]
- [[dump_part()]] - `calls` [EXTRACTED]
- [[gen_step_fixtures.py]] - `contains` [EXTRACTED]
- [[hx()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Fixture_Shell_Emission
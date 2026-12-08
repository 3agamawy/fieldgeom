---
source_file: "tools/gen_step_fixtures.py"
type: "code"
community: "Expected Geometry Data"
location: "L1331"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Expected_Geometry_Data
---

# cstr()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[gen_step_fixtures.py]] · [tools/gen_step_fixtures.py:1331](vscode://file/C:/Users/3agamawy/fieldgeom/tools/gen_step_fixtures.py:1331)

```python
def cstr(s):
    return '"' + s.replace('\\', '\\\\').replace('"', '\\"') + '"'
```
<!-- context:end -->

## Connections
- [[dot-file()]] - `calls` [EXTRACTED]
- [[dump_part()]] - `calls` [EXTRACTED]
- [[gen_step_fixtures.py]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Expected_Geometry_Data
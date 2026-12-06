---
source_file: "tools/gen_step_fixtures.py"
type: "code"
community: "Expected Geometry Data"
location: "L369"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Expected_Geometry_Data
---

# find()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[gen_step_fixtures.py]] · [tools/gen_step_fixtures.py:369](vscode://file/C:/Users/3agamawy/fieldgeom/tools/gen_step_fixtures.py:369)

```python
    def find(a):
        while parent[a] != a:
            a = parent[a]
        return a
```
<!-- context:end -->

## Connections
- [[shell_stats()]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Expected_Geometry_Data
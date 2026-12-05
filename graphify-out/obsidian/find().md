---
source_file: "tools/gen_step_fixtures.py"
type: "code"
community: "Fixture Shell Emission"
location: "L298"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Fixture_Shell_Emission
---

# find()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[gen_step_fixtures.py]] · [tools/gen_step_fixtures.py:298](vscode://file/C:/Users/3agamawy/fieldgeom/tools/gen_step_fixtures.py:298)

```python
    def find(a):
        while parent[a] != a:
            a = parent[a]
        return a
```
<!-- context:end -->

## Connections
- [[shell_stats()]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Fixture_Shell_Emission